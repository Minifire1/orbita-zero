# Orbita Zero

A 2D rocket and space-industry game written in C++ with the `immediate2d.h` library.

The player builds rockets and probes, launches them into orbit around the planet **Terra Nova**, takes photos, collects data and brings it back home, by radio or by landing.

## Project status

The project is in development. Version 1.0 is planned for January 2027, with the feature freeze on 29 December 2026.

**Working so far:**
- Game window with title and subtitle
- Terra Nova planet drawn with an image (texture)
- Moon drawn with an image (texture)
- Random star field (some brighter than others), generated at every launch
- Three comets with soft tails
- Orbit ring around the planet
- Main menu with three buttons: Play, Settings, Catalog (not clickable yet)
- "Credits" label in the top-right corner

**Planned:**
- Clickable menu buttons
- Rocket in orbit around the planet
- Game loop with physics (fixed time step)
- Rocket building (BUILD), with stages, tanks and capsule modules
- Atmosphere, heat and re-entry
- Results screen

## How to open the project

Requirements:
- Windows
- Visual Studio with the "Desktop development with C++" workload
- The `immediate2d.h` file and the `terra_nova.png` and `moon.png` images in the project's working folder

Steps:
1. Open the Visual Studio solution (`orbita-zero.slnx`).
2. Check that the project is set up as a Windows application: **Properties → Linker → System → SubSystem → Windows**.
3. Check that the **Working Directory** (Properties → Debugging → Working Directory) is the folder that contains the PNG images, otherwise the images will not load.
4. Press **F5** (or the green button) to build and run.

## Planned controls

| Key | Action |
|---|---|
| W / S | Throttle up / down |
| Z / X | Full throttle / engine cut-off |
| A / D | Rotate the rocket left / right (1° per press) |
| Space | Next stage / open the parachute |
| , / . | Time acceleration down / up |
| M | Change view (flight / map) |
| P | Pause |
| Esc | Give up and go back to the results |

All controls are single-press, because the library does not detect keys that are held down.

## Project structure

- `orbita-zero/` — game source code (`orbita-zero.cpp`) and Visual Studio project files
- `terra_nova.png`, `moon.png` — planet and Moon images
- `immediate2d.h` — graphics library used by the project
- `Roadmap` — week-by-week work plan
- `README.md` — this file

## Authors

- Galtarossa Mattia
