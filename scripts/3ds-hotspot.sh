#!/usr/bin/env bash
# Temporary hotspot; run as root. State and credentials live in /run only.
set -euo pipefail
state=/run/thinkpad-3ds-hotspot
iface=3dsap0
upstream=wlan0

firewall_allow() {
  if iptables -nL DOCKER-USER >/dev/null 2>&1; then
    iptables -C DOCKER-USER -i "$iface" -o "$upstream" -s 10.93.173.0/24 -m comment --comment thinkpad-3ds-out -j ACCEPT 2>/dev/null || iptables -I DOCKER-USER -i "$iface" -o "$upstream" -s 10.93.173.0/24 -m comment --comment thinkpad-3ds-out -j ACCEPT
    iptables -C DOCKER-USER -i "$upstream" -o "$iface" -d 10.93.173.0/24 -m conntrack --ctstate ESTABLISHED,RELATED -m comment --comment thinkpad-3ds-in -j ACCEPT 2>/dev/null || iptables -I DOCKER-USER -i "$upstream" -o "$iface" -d 10.93.173.0/24 -m conntrack --ctstate ESTABLISHED,RELATED -m comment --comment thinkpad-3ds-in -j ACCEPT
  fi
}

stop() {
  if [[ -f $state/hostapd.pid ]]; then kill "$(cat "$state/hostapd.pid")" 2>/dev/null || true; fi
  if [[ -f $state/dnsmasq.pid ]]; then kill "$(cat "$state/dnsmasq.pid")" 2>/dev/null || true; fi
  nft delete table ip thinkpad_3ds 2>/dev/null || true
  iptables -D DOCKER-USER -i "$iface" -o "$upstream" -s 10.93.173.0/24 -m comment --comment thinkpad-3ds-out -j ACCEPT 2>/dev/null || true
  iptables -D DOCKER-USER -i "$upstream" -o "$iface" -d 10.93.173.0/24 -m conntrack --ctstate ESTABLISHED,RELATED -m comment --comment thinkpad-3ds-in -j ACCEPT 2>/dev/null || true
  ip address del 10.93.173.1/24 dev "$iface" 2>/dev/null || true
  ip link set "$iface" down 2>/dev/null || true
  iw dev "$iface" set type managed 2>/dev/null || true
  nmcli device set "$iface" managed yes 2>/dev/null || true
  if [[ -f $state/ip_forward ]] && [[ $(cat "$state/ip_forward") == 0 ]]; then
    sysctl -q -w net.ipv4.ip_forward=0
  fi
  rm -f "$state/hostapd.pid" "$state/dnsmasq.pid" "$state/hostapd.conf" "$state/ip_forward" "$state/dnsmasq.leases"
  rmdir "$state" 2>/dev/null || true
}

[[ $EUID == 0 ]] || { echo 'Run this script with sudo.' >&2; exit 1; }
case ${1:-} in
  stop) stop; exit ;;
  fix) [[ -f $state/hostapd.pid ]] || { echo 'Hotspot is not running.' >&2; exit 1; }; firewall_allow; echo 'Applied hotspot forwarding exceptions.'; exit ;;
  start) ;;
  *) echo "Usage: sudo bash $0 start|stop|fix" >&2; exit 2 ;;
esac
[[ ! -d $state ]] || { echo 'Hotspot state already exists; stop it first.' >&2; exit 1; }
iw dev "$upstream" link | grep -q 'freq: 2462' || { echo 'Connect wlan0 to 2.4 GHz channel 11 first.' >&2; exit 1; }
ip link show "$iface" >/dev/null
if ip -4 route show | grep -q '10\.93\.173\.'; then echo 'Hotspot subnet conflicts with an existing route.' >&2; exit 1; fi
mkdir -m 700 "$state"
trap 'stop' ERR
sysctl -n net.ipv4.ip_forward > "$state/ip_forward"
password=$(od -An -N12 -tx1 /dev/urandom | tr -d ' \n')
umask 077
cat > "$state/hostapd.conf" <<EOF
interface=$iface
driver=nl80211
ssid=ThinkPad-3DS
hw_mode=g
channel=11
auth_algs=1
wpa=2
wpa_key_mgmt=WPA-PSK
rsn_pairwise=CCMP
wpa_passphrase=$password
EOF
nmcli device set "$iface" managed no
ip link set "$iface" down
iw dev "$iface" set type __ap
ip address add 10.93.173.1/24 dev "$iface"
ip link set "$iface" up
hostapd -B -P "$state/hostapd.pid" "$state/hostapd.conf"
dnsmasq --interface="$iface" --bind-interfaces --except-interface=lo --dhcp-range=10.93.173.20,10.93.173.100,255.255.255.0,12h --dhcp-option=3,10.93.173.1 --dhcp-option=6,10.93.173.1 --dhcp-leasefile="$state/dnsmasq.leases" --pid-file="$state/dnsmasq.pid"
sysctl -q -w net.ipv4.ip_forward=1
nft -f - <<EOF
table ip thinkpad_3ds {
 chain forward { type filter hook forward priority -10; policy accept; iifname "$iface" oifname "$upstream" accept; iifname "$upstream" oifname "$iface" ct state established,related accept; }
 chain postrouting { type nat hook postrouting priority srcnat; policy accept; ip saddr 10.93.173.0/24 oifname "$upstream" masquerade; }
}
EOF
firewall_allow
trap - ERR
printf 'Hotspot started. SSID: ThinkPad-3DS\nPassword: %s\n' "$password"
printf 'Stop with: sudo bash %s stop\n' "$0"
