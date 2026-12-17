# AI and imported code provenance

Use one entry per substantive change. Link the session archive and relevant commit when available; distinguish AI contributions from the student's subsequent changes. Record external code, its source and license, and modifications here too. Git history provides additional evidence but does not replace these notes.

## 2026-12-17 — Repository README

- **Tool and prompt history:** OpenAI Codex; the user requested a simple repository overview and instructions for ftpd, the bridge, and the ThinkPad demo network. The current session archive and final transcript cannot be verified until the turn ends; preserve an export if the hooks do not capture them.
- **Files and commit:** `README.md` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Reviewed the component documentation and scripts and wrote a top-level overview, setup and transfer instructions, controls, and a brief description of the existing hotspot configuration.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compared the documented commands, defaults, dependencies, and controls against the repository scripts and component READMEs. Documentation only; hardware and network operation were not tested in this turn.

## 2026-12-17 — Idle message layout and pacing

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested faster idle scenes, white messages aligned to opposite left corners, and punctuation. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `wiring_walkthrough/matrix_test/matrix_test.ino` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Shortened idle scene holds and changed the cards to white, left-aligned `SIMPLE RULES...` at the top and `COMPLEX WORLDS.` at the bottom. Stopped the active bridge to upload the revised sketch.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** The sketch compiled for Arduino Mbed OS Nano Boards 4.6.0 and was uploaded successfully to the connected Arduino. The new message placement and pacing have not been visually checked by the assistant.

## 2026-12-17 — Idle exhibit and green-to-white cells

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested the proposed idle slideshow, green-to-white aging, and a green 3DS theme. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `wiring_walkthrough/matrix_test/exhibit.h`, `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/README.md`, `scripts/life-bridge.py`, `3ds-app/source/main.c`, `3ds-app/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Added a two-minute inactivity timer, nonblocking title/cards/pattern slideshow, saved-canvas wake behavior, generation-based green-to-white cell colors, an activity command across the 3DS/bridge/Arduino, and green interface accents. The glider gun coordinates in the idle pattern follow the LifeWiki RLE already cited in the project README.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compiled the 3DS app and Arduino sketch and uploaded the Arduino sketch. Host-side checks covered the timeout boundary and timer wrap, color endpoints, title evolution, and pattern cell counts. Exercised TOUC, EDIT, DIFF, PAUS, FAST, and LIFE through the bridge and physical Arduino with acknowledgements. The two-minute slideshow, wake transition, physical color appearance, and updated 3DS app have not been visually tested; ftpd was not open for upload. The previous bridge was stopped to allow firmware upload.

## 2026-12-17 — Exhibit controls and emergent presets

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested removing the educational section, centering the controls, and selecting interesting known patterns. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Reorganized the controls and replaced the presets with a Gosper glider gun, R-pentomino, and Acorn. Pattern cell coordinates were derived from published RLEs, including [Gosper glider gun](https://mail.conwaylife.com/book/periodic_circuitry), [R-pentomino](https://mail.conwaylife.com/wiki/R), and [Acorn](https://conwaylife.com/wiki/Acorn); no external program code was imported. Documented finite wrapping effects.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Built the 3DS app in the devkitPro container and simulated the 36-cell gun from the source coordinates for 120 generations on a 64×64 wrapping grid, observing output beyond its initial area. ftpd was not open, so the new app, screen layout, and physical panel behavior remain untested on the hardware.

## 2026-12-17 — 3DS preset menu

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user confirmed the corrected bottom display worked and requested restoring the pattern presets without the previous corruption. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Added a separate touchscreen preset menu with glider, blinker, R-pentomino, and back buttons, drawn directly in the existing 24-bit framebuffer without a bottom-screen console. Updated controls and instructions.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** The 3DS app compiled in the devkitPro container. The user reported that the preceding canvas fix worked. The new menu was not uploaded because ftpd was not open; its rendering and touch interaction remain untested on the handheld.

## 2026-12-17 — Simplify and repair 3DS canvas

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user reported duplicated canvases and requested a single centered, outlined canvas without a touchscreen preset menu. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Removed the bottom-screen console and menu, restored the expected 24-bit framebuffer format, centered the largest uniformly scaled square for each zoom, and moved zoom controls to the D-pad. Consulted [libctru's console implementation](https://github.com/devkitPro/libctru/blob/master/libctru/source/console.c), which shows console initialization changes the pixel format; this mismatch plausibly explains the reported corruption.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** The 3DS app compiled in the devkitPro container. The app was not uploaded because ftpd was not open; corrected rendering and touch interaction remain to be tested on the handheld.

## 2026-12-17 — 3DS editor zoom, presets and asynchronous drawing

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested button colors, equal-sized cells, zoom, responsive asynchronous drawing, an educational rule graphic, and a touchscreen preset menu; the user also raised future idle mode. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Redesigned the 3DS screens and added 64/32/16-cell zoom, preset controls, corrected button colors, a rule diagram, and a background synchronization thread. The existing Arduino attract mode remains the idle behavior; no automatic post-interaction idle transition was added.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** The 3DS app compiled in the devkitPro container; checked cell scaling and zoom-boundary calculations. ftpd was not open, so the updated app was not uploaded and its rendering, touchscreen controls, asynchronous synchronization, and device performance remain untested on the 3DS.

## 2026-12-17 — Full-grid editor and live drawing

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user reported the exhibit worked and requested a full-screen grid, a centered/color-coded top screen without flicker, and live drawing. The prompt was captured; this turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, `scripts/life-bridge.py`, `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Reworked the touchscreen to show all 64×64 cells, redesigned the top-screen reference, disabled its double buffering and unnecessary redraws, and added paused editing plus checksummed incremental cell updates through the bridge to the Arduino. Stopped the prior bridge and uploaded the revised Arduino firmware.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Built the 3DS app and Arduino sketch; uploaded the sketch. Tested EDIT, DIFF, corrupt DIFF rejection, and LIFE through a local TCP client, bridge, and physical Arduino with expected acknowledgements. The new 3DS app was not uploaded because ftpd was not running; screen rendering, perceived latency, and full handheld-to-panel behavior remain unverified.

## 2026-12-17 — Interactive 3DS Life exhibit

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user confirmed the 3DS-to-laptop test worked and requested the interactive exhibit and full connection. The prompt was captured; this turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, `scripts/life-bridge.py`, `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Built a quadrant-based stylus editor with erase, glider, clear, launch, pause and speed controls; implemented a TCP-to-serial bridge with validated grids and Arduino acknowledgements; changed the Arduino sketch to start in attract mode and handle exhibit controls. Retained the panel wiring and double buffering.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compiled both the 3DS app and Arduino sketch; uploaded the Arduino sketch. Sent a glider and pause, resume and speed commands through the bridge to the physical Arduino and received acknowledgements. The 3DS app has not yet been uploaded or visually tested; ftpd was not open. Earlier the user reported the 3DS-to-laptop test succeeded.

## 2026-12-17 — 3DS socket connection fix

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user reported laptop connection resets during the 3DS network test. The prompt was captured; this turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Replaced the nonblocking connection's `SO_ERROR` check with a blocking connect followed by nonblocking transfer. The former check is a suspected cause of the reset, consistent with [libctru issue 412](https://github.com/devkitPro/libctru/issues/412); it is not yet confirmed on the device. A blocking connect can wait for the system's connection timeout if the laptop is unreachable.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Rebuilt the 3DS app successfully in the devkitPro container. The revised app has not yet been uploaded or tested on the 3DS.

## 2026-12-17 — 3DS to laptop network test

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user confirmed the Arduino glider moved and requested the separate 3DS-to-laptop test. The prompt was captured; this turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/README.md`, `scripts/life-network-test.py`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Replaced the coordinate demo with a TCP test client that sends a fixed packed glider and waits for acknowledgement; added a laptop listener validating checksum and cell positions. Consulted the devkitPro socket example for service initialization; no example source was copied.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Built the 3DS app in the existing devkitPro container. Tested the listener with valid and corrupted packets over local TCP; it accepted and rejected them respectively. The connected 3DS and its ftpd server were not reachable for upload; actual 3DS network behavior remains untested. The user reported the USB glider was moving on the panel.

## 2026-12-17 — USB serial transfer pacing

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user reported `ERROR timeout` when sending the test pattern. This turn's final response and transcript snapshot cannot be verified until the turn ends.
- **Files and commit:** `scripts/send-life-test.py` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Paced the serial packet in small chunks to give the Arduino time to receive it; buffer overflow is a suspected cause of the original timeout, not independently established.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Ran the sender against the connected Arduino and received its `OK` acknowledgement. The panel's visual behavior was not observed by the assistant.

## 2026-12-17 — 3DS hotspot preparation on ThinkPad

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested setting up the 3DS hotspot with eduroam on another ThinkPad. The prompt was captured; this turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and system changes:** `AI_USAGE.md`; activated the existing `3DS upstream 2.4GHz` NetworkManager profile on channel 11. No commit created.
- **AI contribution:** Checked Wi-Fi interface combinations and installed tools, switched eduroam to the 2.4 GHz access point, and prepared the existing hotspot startup procedure. Administrator authentication is needed to create the hotspot interface and start the script.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Adapter reports simultaneous AP and managed mode on one channel; eduroam was connected on channel 11, and an HTTPS request succeeded. Hotspot startup and 3DS internet connectivity remain untested for this attempt.

## 2026-12-15 — Laptop to Arduino Life test

- **Tool and prompt history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested the first stage of the proposed 3DS-to-Arduino pipeline: a laptop sending a known Life pattern over USB. The prompt was captured; this turn's final response and transcript snapshot cannot be verified until the turn ends.
- **Files and commit:** `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/README.md`, `scripts/send-life-test.py`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Added a checksummed packed-grid serial receiver, readiness and acknowledgement messages, and a Python sender for a glider. Updated simulation timing and prevented automatic reseeding of received patterns.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compiled for Arduino Mbed OS Nano Boards 4.6.0 using the locally installed Adafruit libraries. Checked the glider and CRC reference and exercised the sender handshake, packet and acknowledgement against a pseudo-terminal. No Arduino USB device was present, so the sketch has not been uploaded or tested on the physical panel.

## 2026-11-30 — Codex history setup

- **Tool:** OpenAI Codex. Session identifier: not captured automatically; this conversation predates installation of the logger.
- **Prompt history:** This conversation requested a proposal for automatic Codex prompt, response, action, and change logging, then requested implementation. The complete original conversation must be exported or copied into `docs/ai-history/sessions/` manually; this summary is not a verbatim transcript.
- **AI contribution:** Designed and wrote the history hook, its configuration, the repository instructions, and provenance documentation. See the diff for the exact files and changes.
- **Student changes and learning:** To be filled in by the student after review.
- **Verification:** Hook script exercised with synthetic events; see the final assistant response for results and outstanding setup.

## 2026-11-30 — Logging test file

- **Tool:** OpenAI Codex. Session ID: `01a22efb-8394-7ea2-8fde-b97d0ce3d1ff`.
- **Session archive / prompt history:** [Session archive](docs/ai-history/sessions/01a22efb-8394-7ea2-8fde-b97d0ce3d1ff/). The user requested `LOGTEST.md` with the sentence shown in that file. The prompt event was captured; the final response and Stop event cannot be checked until this turn ends.
- **Files and commit:** `LOGTEST.md` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Created the requested file and recorded this entry.
- **Student changes and learning:** To be filled in by the student after review.
- **Verification:** Checked the captured prompt event and the file contents.

## 2026-12-06 — Matrix wiring test sketch

- **Tool:** OpenAI Codex. Session ID: `01a23946-4d7a-7a23-93de-deb86715e38e`.
- **Session archive / prompt history:** [Session archive](docs/ai-history/sessions/01a23946-4d7a-7a23-93de-deb86715e38e/). The user described the completed wiring and asked what to do next. The prompt was captured; this turn's final response and transcript snapshot cannot be confirmed until the turn ends.
- **Files and commit:** `wiring_walkthrough/matrix_test/matrix_test.ino` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Created a separate Protomatter test sketch using the user's signal map and four small colored squares. Consulted the library's published example and Arduino pinout; no external code was copied verbatim.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compared the pin map and Protomatter constructor to the published documentation. The local CLI has no Nano board core or display libraries installed, so the sketch has not been compiled, uploaded, or tested on hardware.

## 2026-12-06 — Protomatter Mbed Nano compatibility

- **Tool:** OpenAI Codex. Session ID: `01a23946-4d7a-7a23-93de-deb86715e38e`.
- **Session archive / prompt history:** [Session archive](docs/ai-history/sessions/01a23946-4d7a-7a23-93de-deb86715e38e/). The user supplied the compile error and requested an independently assessed, recorded fix. The prompt was captured; final response and transcript for this turn cannot be checked until the turn ends. The earlier fix on another machine is not available in this session.
- **Files and commit:** `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/README.md`, `wiring_walkthrough/matrix_test/src/protomatter/`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Reproduced the error, copied the installed Protomatter 1.7.1 source into the sketch, and implemented an Mbed Nano-specific pin mapping, GPIO register handling, C/C++ bridge, and interrupt registration. Documented dependencies and the unverified hardware limitations.
- **External source:** [Adafruit Protomatter](https://github.com/adafruit/Adafruit_Protomatter), version 1.7.1. The source headers identify a BSD license and require their notices to be retained; no separate license file was present in the installed library or upstream repository. Original source notices are retained in copied files.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Reproduced the original compile failure with Arduino Mbed OS Nano Boards 4.6.0. The project-local sketch compiles with Adafruit GFX 2.0.0 and BusIO 1.17.4; inspected the linked ELF for the TIMER4 handler. No upload or hardware test was performed.

## 2026-12-06 — Panel patterns and Game of Life

- **Tool:** OpenAI Codex. Session ID: `01a23946-4d7a-7a23-93de-deb86715e38e`.
- **Session archive / prompt history:** [Session archive](docs/ai-history/sessions/01a23946-4d7a-7a23-93de-deb86715e38e/). The user reported the four-square test worked and requested Game of Life and additional display tests. The prompt was captured; this turn's final response and transcript snapshot cannot be verified until the turn ends.
- **Files and commit:** `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/life.h`, `wiring_walkthrough/matrix_test/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Added startup color and alignment patterns, a wrapping 64×64 Life simulation with periodic reseeding, and usage notes. Preserved the established pin mapping.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compiled for Arduino Mbed OS Nano Boards 4.6.0. Ran host-side checks of a still-life block, two phases of a blinker, and edge wrapping. The user reported the previous four-square test worked; the new sketch has not been uploaded or tested on hardware by the assistant.

## 2026-12-06 — Life display flicker investigation

- **Tool:** OpenAI Codex. Session ID: `01a23946-4d7a-7a23-93de-deb86715e38e`.
- **Session archive / prompt history:** [Session archive](docs/ai-history/sessions/01a23946-4d7a-7a23-93de-deb86715e38e/). The user reported that the patterns worked but continuing Life cells flickered at generation changes and asked about software versus capacitors. The prompt was captured; this turn's final response and transcript cannot be checked until the turn ends.
- **Files and commit:** `wiring_walkthrough/matrix_test/matrix_test.ino`, `wiring_walkthrough/matrix_test/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Examined Protomatter's frame conversion and enabled its double-buffering option as a targeted test for update tearing. Documented the hardware-test status.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Compiled successfully for Arduino Mbed OS Nano Boards 4.6.0. The user reported the previous patterns worked; the double-buffer change has not been tested on the display by the assistant.

## 2026-12-15 — 3DS hotspot setup attempt

- **Tool and history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user requested a 3DS-compatible hotspot sharing the ThinkPad's Wi-Fi connection. This turn's final response and transcript snapshot cannot be verified until the turn ends; review the archive for private information before sharing or committing it.
- **Files and system changes:** `AI_USAGE.md`; no commit created. Created NetworkManager profiles `3DS upstream 2.4GHz` and `3DS Hotspot`, and the user created wireless interface `3dsap0`. The hotspot profile contains a generated password, which is not recorded here.
- **AI contribution:** Checked adapter capabilities, switched the upstream connection to a separate 2.4 GHz profile, and created a WPA2-AES shared hotspot profile. The hotspot activation failed and remains unfinished.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** `iw list` reports simultaneous managed and AP modes on one channel; the upstream connected on channel 11 and an HTTPS request succeeded. NetworkManager could not initialize the second interface; no 3DS connection or sharing test has succeeded.

## 2026-12-15 — Direct hotspot startup script

- **Tool and history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user installed hostapd and asked to continue. The current turn's final response and transcript snapshot cannot be verified until the turn ends.
- **Files and commit:** `scripts/3ds-hotspot.sh` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Wrote a temporary hostapd, DHCP, DNS and NAT startup/cleanup script for the existing channel 11 connection, with a randomly generated password kept outside the repository.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** `bash -n` passed. After the user ran the script, `iw dev` showed the AP and upstream simultaneously on channel 11, the hotspot interface had its intended address, IP forwarding was enabled, and an HTTPS request from the laptop succeeded. No client was associated during inspection; 3DS connectivity, DNS and forwarding remain untested. The firewall table could not be inspected without root.

## 2026-12-15 — Hotspot forwarding fix

- **Tool and history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cbc-b3b8-7682-a6db-fdd5f78787a8/). The user reported that the 3DS connected but could not reach the internet. The current turn's final response and transcript snapshot cannot yet be checked.
- **Files and commit:** `scripts/3ds-hotspot.sh` and `AI_USAGE.md`; no commit created.
- **AI contribution:** Diagnosed the existing Docker forwarding chain's drop policy and added scoped `DOCKER-USER` exceptions, a command to apply them to the active hotspot, and cleanup on stop.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** The 3DS received a hotspot IP address, and a DNS query to the hotspot gateway succeeded. Inspected the user-supplied firewall rules and passed `bash -n`; the forwarding fix has not yet been applied or tested.

## 2026-12-15 — 3DS build and FTP workflow

- **Tool and history:** OpenAI Codex; [session archive](docs/ai-history/sessions/01a27cca-b07f-7e71-9ea7-d2ca0c9d094f/). The user confirmed the hotspot internet worked, installed ftpd, and requested a development workflow. This turn's final response and transcript snapshot cannot be checked until the turn ends.
- **Files and commit:** `3ds-app/source/main.c`, `3ds-app/build.sh`, `3ds-app/send.sh`, `3ds-app/.gitignore`, `3ds-app/README.md`, and `AI_USAGE.md`; no commit created.
- **AI contribution:** Added a touchscreen test and repeatable container build and FTP upload workflow. The build uses the official devkitPro image and its application Makefile at build time; no example source was copied into the repository. The user reported that the hotspot forwarding fix provided internet access.
- **External tools:** [devkitPro devkitARM Docker image](https://hub.docker.com/r/devkitpro/devkitarm), pinned by digest in the build script; its components have their own licenses within the image. No external source files were imported into the repository.
- **Student changes and learning:** To be filled in by the student.
- **Verification:** Container build produced a `.3dsx`; both scripts passed `bash -n`. Uploaded the binary successfully to the connected 3DS via ftpd. Launch and touchscreen input on the 3DS have not yet been verified.

## Entry template

- **Date and tool:**
- **Session archive / prompt history:**
- **Files and commit:**
- **AI or external source contribution:**
- **Source URL and license (if imported code):**
- **Student changes to the contribution:**
- **Verification and what I learned:**
