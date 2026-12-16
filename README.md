# Orbita Zero

A 2D rocket and space-industry game written in C++ with the `immediate2d.h` library.
Build rockets and probes, launch them into orbit around **Terra Nova**, take photos,
collect data, and bring them home — by radio relay or by landing.

[![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=c%2b%2b&logoColor=white)]()
[![Windows](https://img.shields.io/badge/Windows-0078D6?logo=windows&logoColor=white)]()
[![Status: In Development](https://img.shields.io/badge/status-in%20development-orange)]()

## Overview

Orbita Zero is a 2D reinterpretation of a space-flight simulator. The player
constructs multi-stage rockets, launches them, achieves orbit, deploys probes or
capsules, and recovers the payload. The game loop covers the full mission:
build, launch, orbit, operate, and return.

## Project Status

| Item | Value |
|:---|:---|
| Current version | 0.0.1 |
| Feature freeze | 29 December 2026 |
| Target 1.0 release | January 2027 |

### Shipped (v0.0.1)

- Game window with title and subtitle
- Planet with atmospheric halo, oceans, and landmasses
- Moon with shading and craters
- Procedural star field (variable brightness)
- Three comets with gradient tails
- Orbital ring around the planet

## Roadmap

### M1 — Core Rendering & Environment (done)

| Task | Status |
|:---|:---:|
| Game window, title, subtitle | done |
| Planet rendering (halo, oceans, land) | done |
| Moon with shading and craters | done |
| Procedural star field | done |
| Comet rendering (3, gradient tails) | done |
| Orbital ring | done |

### M2 — Physics & Game Loop

| Task | Details |
|:---|:---|
| Fixed-timestep game loop | Deterministic physics at a fixed Hz, decoupled from render rate |
| Rocket in orbit | Circular and elliptical orbits around Terra Nova; gravitational model |
| Thrust model | Main engine + RCS; thrust vector aligned with rocket heading |
| Stage separation | Sequential stage drops; mass and thrust update on separation |
| Parachute / descent | Deployable parachute for sub-orbital return; drag model |
| Time warp | 1x / 4x / 16x / 64x speed toggle |

### M3 — Build Mode

| Task | Details |
|:---|:---|
| Build screen UI | Side panel with part list; drag or click to attach |
| Part catalog | Stages (fuel tank + engine), fairing, capsule, probe core, parachute, RCS |
| Stack rules | Parts attach in a vertical stack; center-of-mass calculation |
| Mass / thrust / Isp per part | Each part has fixed values; total computed on the fly |
| Save / load designs | Persist rocket configurations to disk |

### M4 — Atmosphere, Reentry & Heat

| Task | Details |
|:---|:---|
| Atmospheric density model | Exponential falloff with altitude |
| Aerodynamic drag | Drag force proportional to density, velocity squared, and cross-section |
| Reentry heating | Kinetic energy converted to heat; visual glow; thermal failure threshold |
| Reentry corridor | Player must manage angle of entry to survive |

### M5 — Mission Operations

| Task | Details |
|:---|:---|
| Probe deployment | Detach probe core in orbit; autonomous orbit |
| Photo / data collection | Probe captures data while in range of a surface region |
| Radio relay | Transmit data to ground without landing (requires line-of-sight) |
| Capsule landing | Powered or parachute-assisted landing; splashdown on oceans |
| Mission results screen | Score, data collected, photos, distance, time |

### M6 — UI & Polish

| Task | Details |
|:---|:---|
| Main menu | New game, load, quit |
| HUD | Altitude, velocity, fuel, G-force, time |
| Map view | Top-down orbital view with trajectory prediction |
| Flight view | Chased camera behind the rocket |
| Pause / abort | Pause (P), abort to results (Esc) |
| Sound (optional) | Engine, separation, reentry, UI |

### M7 — Release

| Task | Details |
|:---|:---|
| Feature freeze | 29 December 2026 |
| Bug-fix window | 30 Dec – 15 Jan |
| v1.0 tag & release | January 2027 |

## Requirements

- **OS:** Windows 10/11
- **IDE:** Visual Studio (workload: "Desktop development with C++")
- **Library:** `immediate2d.h` in the project folder

## Build & Run

1. Open `orbitaZero.slnx` in Visual Studio.
2. Confirm the project subsystem is set to Windows:
   **Project Properties → Linker → System → SubSystem → Windows**
3. Press **F5** (or the green Run button) to build and launch.

## Controls

| Key | Action |
|:---:|:---|
| W / S | Throttle up / down |
| Z / X | Max throttle / engines off |
| A / D | Rotate left / right (1 degree per press) |
| Space | Next stage / deploy parachute |
| , / . | Time warp down / up |
| M | Toggle view (flight / map) |
| P | Pause |
| Esc | Abort and return to results |

> All controls are single-press; `immediate2d.h` does not report held keys.
