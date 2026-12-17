# Conway's Game of Life exhibit

This repository contains an interactive 64×64 LED matrix exhibit for Conway's Game of Life. A Nintendo 3DS acts as the drawing controller, a ThinkPad relays commands, and an Arduino Nano 33 BLE Sense Rev2 runs the simulation and drives the panel. Life's simple neighbor rules produce moving and changing patterns; the grid wraps at its edges.

The 3DS sends drawings and controls over Wi-Fi to `scripts/life-bridge.py` on the laptop. The bridge checks the messages and forwards them over USB serial to the Arduino, which acknowledges them and updates the display. After two minutes without controller input, the display runs an idle slideshow; interacting with the controller wakes it.

## Set up and run

1. Wire the panel and upload `wiring_walkthrough/matrix_test` to the Arduino. See the [matrix README](wiring_walkthrough/matrix_test/README.md) for board selection, dependencies, build instructions, and serial details, and [parts and wiring notes](wiring_walkthrough/PARTS.MD) for the hardware.
2. Connect the Arduino to the ThinkPad over USB and connect the 3DS to the ThinkPad's demo hotspot. Build and transfer the 3DS app as described below.
3. Close any serial monitor, identify the Arduino port with `arduino-cli board list`, and start the bridge from the repository root:

   ```sh
   python3 scripts/life-bridge.py /dev/ttyACM0
   ```

   Substitute the actual port. Python 3 and pyserial are required (`python-pyserial` on Arch Linux). Wait for `Ready`, leave the bridge running, and launch `life-3ds` from the 3DS Homebrew Launcher. By default the bridge listens on `10.93.173.1:49530`, the address expected by the app. Press Ctrl+C to stop it. If the hotspot or Arduino disconnects, reconnect and restart the bridge.

Draw with the stylus; hold L to erase. A launches the drawing, B pauses or resumes, X clears, R changes speed, and Y opens the preset menu. D-pad up zooms in after selecting a location; D-pad down returns to the full grid. START exits. The canvas is the editable starting pattern, not a live view of the running simulation. See the [3DS app README](3ds-app/README.md) for detailed controls and troubleshooting.

## Build and transfer with ftpd

The 3DS needs Homebrew Launcher and ftpd installed. On the ThinkPad, Docker must be running and accessible to your user. From the repository root:

```sh
bash 3ds-app/build.sh
```

This builds `3ds-app/out/life-3ds.3dsx` using a pinned devkitPro Docker image; the first build may download the image. Connect the 3DS to the hotspot, open ftpd, and leave it open. Note the IP address and port shown on its screen, then run:

```sh
bash 3ds-app/send.sh <3ds-ip> <ftpd-port>
```

The script uses `curl` to upload the built app to `/3ds/life-3ds.3dsx` on the SD card. Exit ftpd and launch `life-3ds` from Homebrew Launcher. Rebuild and repeat the transfer after changing the app. ftpd uses plain FTP and the script assumes anonymous access; use a trusted private network and close ftpd when finished.

## ThinkPad demo network

The current Linux demo uses `scripts/3ds-hotspot.sh`: `wlan0` connects to the upstream 2.4 GHz network on channel 11, while a second wireless interface, `3dsap0`, provides the WPA2 hotspot `ThinkPad-3DS`. The adapter must support simultaneous managed and access point operation on the same channel. The script expects those interface names and an existing `3dsap0`, plus hostapd, dnsmasq, nftables, iptables, iw, and NetworkManager tools.

```sh
sudo bash scripts/3ds-hotspot.sh start
```

Connect the 3DS using the password printed at startup; a new password is generated each time. The laptop is `10.93.173.1` on the hotspot. The script also configures DHCP and internet forwarding through `wlan0`. Stop the hotspot when done:

```sh
sudo bash scripts/3ds-hotspot.sh stop
```

For more on the project components, see [3DS app development](3ds-app/README.md) and the [Arduino matrix sketch](wiring_walkthrough/matrix_test/README.md).
