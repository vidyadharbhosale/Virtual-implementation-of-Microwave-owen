# Microwave Oven Firmware – PIC16F877A (PICSimLab Simulation)

This repository contains the firmware for a **multi–mode microwave oven**, written in **Embedded C** for the **PIC16F877A** microcontroller and tested using **PICSimLab**.

The project was developed as part of training at **Emertxe Information Technologies**.

## Features

- Four operating modes:
  - **Micro Mode** – Standard microwave heating with time input.
  - **Grill Mode** – Grill mode with user–defined time.
  - **Convection Mode** – Temperature–based pre–heating followed by timed cooking.
  - **Start / Quick Start Mode** – Immediate 30–second run, extendable in +30s steps.
- **Matrix keypad** user interface for:
  - Mode selection
  - Time entry (MM:SS)
  - Temperature entry (up to 180 °C)
- **16x4 Character LCD (CLCD)** UI:
  - Power–on banner
  - Mode menu
  - Time and temperature prompts
  - Live countdown display
  - "Time up" notification
- Uses **Timer2** and a simple ISR to:
  - Drive cooking countdown
  - Handle convection pre–heat countdown
- Simulated **fan** and **buzzer** outputs.

## Repository Structure

```text
microwave-oven/
├── src/
│   ├── main.c             # Main state machine and top–level control
│   ├── microoven.c        # Mode logic, time / temp handling, UI text
│   ├── clcd.c             # CLCD driver skeleton (board–specific)
│   ├── matrix_keypad.c    # Keypad driver skeleton
│   └── timers.c           # Timer2 init + ISR skeleton
├── include/
│   ├── main.h
│   ├── microoven.h
│   ├── clcd.h
│   ├── matrix_keypad.h
│   └── timers.h
├── docs/
│   └── REQUIREMENTS_AND_DESIGN.md  # Summary based on Emertxe RDD
├── README.md
└── LICENSE
```

## Build & Simulation

1. Open **MPLAB X** and create a new project for **PIC16F877A** using XC8.
2. Add all files from `src/` and `include/` to the project.
3. Configure your CLCD and keypad pin connections inside:
   - `clcd.c`
   - `matrix_keypad.c`
   - `main.h` (FAN / BUZZER mappings)
4. Compile the project to generate a `.hex` file.
5. Open **PICSimLab**, select the appropriate PIC16F877A board, and:
   - Load the compiled `.hex` file.
   - Map the virtual CLCD, keypad, fan (LED) and buzzer according to your wiring.

## How It Works – High Level

The firmware uses a **finite state machine** driven by `operational_flag`:

- `POWER_ON_SCREEN` – Show banner and transition to `MENU_SCREEN`.
- `MENU_SCREEN` – User selects 1–4 for Micro / Grill / Convection / Start modes.
- `MICRO_MODE` / `GRILL_MODE` – Call `set_time()` to capture MM:SS and then run.
- `CONVECTION_MODE` – Call `set_temp()` to capture temperature and perform pre–heat.
- `DISPLAY_TIME` – Shows countdown and responds to Start / Pause / Stop keys.
- `PAUSE` / `STOP` – Handle runtime control and return to menu when finished.
- `START_MODE` – Quick 30–second heating using `heat_food()`.

Timer2 ISR ticks down `sec`, `min` and `pre_heat_time` for real–time behaviour.

## Requirements & Design

See `docs/REQUIREMENTS_AND_DESIGN.md` for a short summary derived from the
Emertxe Requirements & Design Document (RDD) for the Microwave Oven project.

## License

This project is provided under the **MIT License** – see `LICENSE` for details.
