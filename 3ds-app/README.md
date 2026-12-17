# 3DS app development

This directory contains the 3DS Life exhibit controller. The source is `source/main.c`.

Build on the ThinkPad from the repository root:

```sh
bash 3ds-app/build.sh
```

The build uses Docker and a pinned official devkitPro image. Docker must be running and your user must be able to use it. On first use Docker downloads the image. The result is `3ds-app/out/life-3ds.3dsx`; generated output is ignored by Git.

To test with ftpd:

1. Connect the 3DS to the ThinkPad hotspot and open ftpd. Leave it open and note the IP address and port shown on its screen.
2. On the ThinkPad, run `bash 3ds-app/send.sh <3ds-ip> <ftpd-port>` with those values. It uploads the build to `/3ds/life-3ds.3dsx` on the SD card.
3. Exit ftpd, open Homebrew Launcher and launch `life-3ds`. Press START to exit. Edit the source, rebuild and repeat.

## Run the exhibit

Upload the current `wiring_walkthrough/matrix_test` sketch to the Arduino and connect it over USB. With the hotspot running and the 3DS connected to `ThinkPad-3DS`, close any serial monitor or old network test listener and start the bridge from the repository root:

```sh
python3 scripts/life-bridge.py /dev/ttyACM0
```

Replace `/dev/ttyACM0` with the Arduino port shown by `arduino-cli board list`. Wait for `Ready`, leave the bridge running, and launch `life-3ds` on the 3DS. The centered canvas shows the 64×64 world with uniform 3×3-pixel cells. Press D-pad **up**, then tap a location on the grid to view 32×32 at 7×7 pixels per cell; repeat for 16×16 at 14×14 pixels per cell. D-pad **down** returns directly to the full grid. Only live cells and the canvas outline are visible.

Draw with the stylus and hold L while drawing to erase. Press Y to open the preset menu and tap **GLIDER-GUN**, **R-PENTOMINO**, or **ACORN**. Selecting a preset replaces the canvas and switches to full view; the gun starts near the top, while the smaller seeds start near the center. Tap **BACK**, or press B or Y, to return without changing the canvas. X clears the canvas. The first edit synchronizes the canvas and pauses the matrix; subsequent changes are sent as small batches of cells in the background, so drawing on the 3DS does not wait for network acknowledgements. The panel may lag while changes are in flight. A launches the drawing and resumes evolution, B toggles pause on the canvas, R cycles speed, and START exits. The panel wraps at the edges. The touch canvas represents the starting drawing, not the live simulation. The top screen shows the controls in the physical button colors.

The [Gosper glider gun](https://conwaylife.com/wiki/Gosper_glider_gun) repeatedly emits gliders; it is a gun, not a self-replicating copy of itself. The [R-pentomino](https://conwaylife.com/wiki/R-pentomino) and [Acorn](https://conwaylife.com/wiki/Acorn) are small seeds with complex long-term evolution. On this finite, wrapping panel, outgoing patterns can return and collide with their source, so their behavior and lifetimes differ from the published infinite-grid examples. Pattern coordinates were derived from LifeWiki's published RLEs.

The bridge listens only on hotspot address `10.93.173.1`, TCP port 49530, and requires pyserial (`python-pyserial` on Arch). A successful response means the Arduino acknowledged the operation. An error or timeout can leave the outcome uncertain; check the panel before retrying pause or speed, as those are toggles. The network worker retries pending edits and resynchronizes the whole canvas after a failed update. Launch, pause, and speed commands are not automatically retried. Ctrl+C stops the bridge. If the hotspot or Arduino disconnects, restart the bridge after reconnecting. Network activity runs separately from the drawing screen, but exiting the app may wait for an in-progress connection attempt to finish.

After two minutes without controller input, the Arduino runs an idle slideshow
with an evolving LIFE title, short messages, and preset patterns. New cells are
green and cells that survive multiple generations become white. Interacting
with the controller wakes the panel and restores the latest editable canvas,
paused; the triggering action is then applied (so A launches it). The 3DS, bridge and Arduino must all run versions that support the
activity signal for menu and zoom input to wake the panel.

ftpd is plain FTP; use it only on a trusted private network and close it when finished. This upload command assumes ftpd's default anonymous access. The hotspot password changes whenever the hotspot is restarted, so reconnect the 3DS with the newly printed password.

For quicker repeated launches, Homebrew Launcher's Y-button netloader and `3dslink` can send and start a `.3dsx` directly; see [devkitPro's Homebrew Launcher documentation](https://github.com/devkitPro/3ds-hbmenu#netloader).
