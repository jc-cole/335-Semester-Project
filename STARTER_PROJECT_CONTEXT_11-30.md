CS 335 Semester Project — Context

I'm working on a semester project for CS 335 (Computer Organization) at UMass Amherst. I want you to understand the overall project, its hardware, and my goals so you can help me develop, debug, and improve it.

General Project Idea

I'm building an interactive cellular automata simulation machine, centered around Conway's Game of Life.

The idea is to create a visually interesting, interactive exhibit that demonstrates how complex, emergent behavior can arise from simple rules.

Rather than simply displaying a predetermined animation, I want users to interact with the simulation, potentially by creating initial cell configurations, selecting rules, or competing against another player.

Some ideas I've considered include:

Conway's Game of Life: Run the classic cellular automaton on an LED matrix, with cells evolving over successive generations.

Interactive configuration: Allow users to draw or otherwise specify initial cell states.

Multicolored cells: Use RGB colors to distinguish different states, populations, or players.

Competitive cellular automata: Experiment with a two-player mode in which players establish their own populations and compete for territory or survival, somewhat like a visual simulation of two competing organisms spreading across a grid.

Alternative cellular automata: Potentially implement other rulesets that produce interesting visual patterns.

The overarching goal is to build something visually appealing, technically interesting, and fun to demonstrate.

These are ideas rather than finalized requirements. The immediate priority is getting the hardware working and establishing a foundation for rendering and simulating cellular automata.

Hardware

Microcontroller

Arduino Nano 33 BLE

Uses the Nordic nRF52840 microcontroller.

ARM Cortex-M4F processor, 64 MHz.

256 KB RAM, 1 MB flash.

3.3V GPIO logic.

Programmed using the Arduino ecosystem (C/C++).

The project must run on the microcontroller itself, without requiring a computer to execute the simulation.

The course has also involved ARM assembly programming, although I haven't committed to writing the semester project in assembly.

LED Display

Coolwell / Waveshare-compatible RGB LED Matrix, 64×64, P3

64 × 64 pixel resolution (4,096 individually addressable RGB pixels).

3 mm pixel pitch (P3).

Approximately 192 × 192 mm physical dimensions.

HUB75-style RGB LED matrix interface.

Requires an external 5V power supply.

The Nano 33 BLE uses 3.3V logic, so level shifting may be needed for reliable communication with the 5V display.

This is a raw LED matrix panel, not a conventional monitor. The microcontroller is responsible for driving it.

I've previously experimented with the Adafruit Protomatter library as a potential method for controlling the panel. Protomatter compiled successfully using the Arduino Mbed OS Nano Boards core version 4.6.0, but that does not necessarily mean the display is fully operational yet.

Additional Hardware

Depending on the final design, I may use:

Joysticks, buttons, or other physical controls.

Logic-level shifters for the HUB75 display.

An external 5V power supply with sufficient current capacity.

A protoboard or breadboard for wiring and supporting circuitry.

The exact input hardware and control scheme are not finalized.

Software Goals

I envision the software being organized around a few logical components:

Display driver: Initialize and control the RGB LED matrix, including drawing individual pixels and updating the screen.

Simulation engine: Maintain a grid of cells, apply cellular automaton rules, and calculate successive generations.

Input handling: Read user controls and allow interaction with the simulation.

Application/game logic: Manage simulation states, modes, pause/play behavior, resetting, and potentially competitive gameplay.

For Conway's Game of Life, a 64×64 grid fits naturally onto the 64×64 display, allowing one LED per cell.

Performance and memory usage matter because the entire simulation and display driver will run on the nRF52840.

The implementation should ideally be modular enough to support additional cellular automata rulesets without rewriting the entire application.

Project Constraints and Priorities

This is an embedded systems course project, not a desktop application.

The Arduino Nano 33 BLE should perform the actual computation and display control.

Hardware limitations, memory constraints, GPIO availability, refresh rates, and electrical compatibility need to be considered.

I want to understand the implementation rather than blindly copying complicated library code.

Favor straightforward, maintainable C/C++ and explain embedded-specific decisions when necessary.

Avoid unnecessary abstractions or dependencies.

Keep the eventual classroom demonstration in mind: the project should be reliable, visually impressive, and relatively easy for someone unfamiliar with cellular automata to interact with.

Current Status

The overall concept and display hardware have been selected, but the implementation is still evolving.

Do not assume that the matrix is already working or that the input devices, game rules, or software architecture are finalized.

When helping with this project, treat this document as background context rather than a rigid specification. Adapt to the actual repository contents and the implementation decisions we make as development progresses.

The central vision is a standalone, interactive, 64×64 RGB cellular automata exhibit powered by an Arduino Nano 33 BLE, showcasing emergent complexity through visually engaging simulations and possibly competitive gameplay.


