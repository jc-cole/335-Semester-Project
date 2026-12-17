# Life exhibit and Nano 33 BLE Sense Rev2 compatibility

Open `matrix_test.ino` in the Arduino IDE and select **Arduino Nano 33 BLE
Sense Rev2** using the **Arduino Mbed OS Nano Boards** package. The test uses
the signal assignments listed in the sketch. The user reported that the panel
tests and Life animation worked, with flicker at generation changes.

The sketch uses Protomatter's double buffering to avoid updating a frame while
the panel is displaying it. The user reported flicker at Life generation
changes before double buffering was enabled; its effect still needs testing.

On startup, the panel immediately runs Conway's Game of Life on a 64 by 64
grid. Edges wrap around. After two minutes without controller activity, it
cycles through an evolving LIFE title, short title cards, a glider gun,
R-pentomino, and Acorn. A controller action wakes the exhibit and restores
the latest editable canvas paused; if no canvas has been sent, it is empty.
New live cells are green and surviving cells gradually become white; these
colors do not change the Life rules. Visitor patterns do not automatically
reseed. The laptop bridge can pause or resume and cycle through three speeds.
The Arduino's idle timer does not require internet or a connected 3DS.

To test the laptop-to-Arduino link, upload this updated sketch, connect the
Arduino by USB, close the Arduino IDE serial monitor, and identify the port
with `arduino-cli board list`. From the repository root run:

```sh
python3 scripts/send-life-test.py /dev/ttyACM0
```

Replace the port with the one reported for the board. The script requires
Python and pyserial (`python-pyserial` on Arch Linux). It sends a glider and
reports whether the Arduino accepted it. The
glider should move diagonally on the panel. A received pattern is not subject
to the 300-generation random reseed; reset the board to return to random mode.

The serial protocol uses 115200 baud. `PING` receives `READY`; `LIFE` starts a
512-byte row-major grid followed by its little-endian CRC-32 (standard
IEEE/zlib CRC-32). Each row is eight bytes; within each byte the leftmost cell
is the most significant bit. A valid grid is displayed before the board sends
`OK`; bad checksums or incomplete transfers yield `ERROR`. `EDIT` uses the same
grid packet as `LIFE` but pauses evolution. `DIFF` contains a count byte (1–64),
that many x/y/state byte triples, and a little-endian CRC-32 of the count and
triples. It applies a validated batch while paused. `TOUC` records controller
activity and wakes the exhibit if it is idle. `PAUS` toggles
pause and `FAST` cycles speed; both return `OK`. See the 3DS app README for
the complete exhibit setup.

The sketch contains a project-local copy of the `src` directory from
[Adafruit Protomatter 1.7.1](https://github.com/adafruit/Adafruit_Protomatter).
Its original source headers identify a BSD license and require preserving the
source notices; those notices remain in the copied files. The distributed
library did not contain a separate license file. The local copy is only used by
this sketch and does not modify the separately installed library.

The local `arch/nrf52.h` adds an Mbed Nano-specific pin/register mapping,
32-bit GPIO accesses, and timer interrupt registration. `mbed_pin_bridge.cpp`
bridges calls from the library's C code to the Arduino Mbed C++ pin API. The
driver uses hardware TIMER4, which may conflict with other software using it.
The user reported that the earlier four-square sketch worked with these changes
on their board and display; broader compatibility has not been established.

Dependencies used for the verified build: Arduino CLI, Arduino Mbed OS Nano
Boards 4.6.0, Adafruit GFX Library 2.0.0, and Adafruit BusIO 1.17.4. The
locally copied Protomatter code is compiled with the sketch, so installing a
second patched library is unnecessary. To compile from the repository root:

```sh
arduino-cli compile --fqbn arduino:mbed_nano:nano33ble wiring_walkthrough/matrix_test
```

Use the original sketch in this directory rather than copying only the `.ino`
file elsewhere; the accompanying `src` directory is needed. If the sketch is
later moved, move that directory along with it.
