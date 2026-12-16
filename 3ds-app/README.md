# 3DS app development

This directory contains an initial touchscreen test, not yet the Life editor or Arduino connection. The source is `source/main.c`.

Build on the ThinkPad from the repository root:

```sh
bash 3ds-app/build.sh
```

The build uses Docker and a pinned official devkitPro image. Docker must be running and your user must be able to use it. On first use Docker downloads the image. The result is `3ds-app/out/life-3ds.3dsx`; generated output is ignored by Git.

To test with ftpd:

1. Connect the 3DS to the ThinkPad hotspot and open ftpd. Leave it open and note the IP address and port shown on its screen.
2. On the ThinkPad, run `bash 3ds-app/send.sh <3ds-ip> <ftpd-port>` with those values. It uploads the build to `/3ds/life-3ds.3dsx` on the SD card.
3. Exit ftpd, open Homebrew Launcher and launch `life-3ds`. Touch the bottom screen to check input; press START to exit. Edit the source, rebuild and repeat.

ftpd is plain FTP; use it only on a trusted private network and close it when finished. This upload command assumes ftpd's default anonymous access. The hotspot password changes whenever the hotspot is restarted, so reconnect the 3DS with the newly printed password.

For quicker repeated launches, Homebrew Launcher's Y-button netloader and `3dslink` can send and start a `.3dsx` directly; see [devkitPro's Homebrew Launcher documentation](https://github.com/devkitPro/3ds-hbmenu#netloader).
