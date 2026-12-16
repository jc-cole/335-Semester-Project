#!/usr/bin/env bash
set -euo pipefail
project_dir=$(cd -- "$(dirname -- "$0")" && pwd)
if [[ $# != 2 ]]; then echo "Usage: bash $0 <3ds-ip> <ftpd-port>" >&2; exit 2; fi
python3 -c 'import ipaddress,sys; ipaddress.IPv4Address(sys.argv[1]); p=int(sys.argv[2]); assert 1 <= p <= 65535' "$1" "$2" || { echo 'Invalid IPv4 address or port.' >&2; exit 2; }
file="$project_dir/out/life-3ds.3dsx"
[[ -f $file ]] || { echo 'Build the app first: bash 3ds-app/build.sh' >&2; exit 1; }
curl --fail --show-error --ftp-create-dirs --upload-file "$file" "ftp://$1:$2/3ds/life-3ds.3dsx"
echo 'Uploaded to /3ds/life-3ds.3dsx; launch it from Homebrew Launcher.'
