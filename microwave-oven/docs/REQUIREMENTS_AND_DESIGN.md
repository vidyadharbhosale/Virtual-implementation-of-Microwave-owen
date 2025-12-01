# Microwave Oven – Requirements & Design (Summary)

This document is a concise summary of the original **Requirements & Design Document (RDD)**
from Emertxe Information Technologies for the **Microwave Oven** training project.

## Purpose

- Capture and validate the functional requirements for a simulated microwave oven.
- Provide a reference for students implementing the project on a PIC microcontroller
  and emulator (PICSimLab).

## Scope

- A **simulated microwave oven** that:
  - Displays a power–on message.
  - Offers multiple cooking modes (Micro, Grill, Convection, Start).
  - Accepts user input through a matrix keypad.
  - Shows prompts and runtime status on a CLCD.
  - Uses timers and simple peripherals (fan, buzzer) to emulate real behaviour.

## Assumptions

- All events are generated in a **lab / emulator environment**.
- No real magnetron or high–voltage hardware is involved.
- The project focuses on **embedded firmware and UI logic**.

## Core Functional Requirements

1. **Power–On Screen**
   - On reset, display a "Powering ON – Microwave Oven" banner with bar graphics.

2. **Cooking Mode Screen**
   - Show:
     - `1. Micro`
     - `2. Grill`
     - `3. Convection`
     - `4. Start`
   - Keys `1`–`4` select the corresponding mode.

3. **Micro Mode**
   - Show power (e.g., `Power = 900W`) briefly.
   - Prompt user to **set time (MM:SS)**.
   - Keys `0`–`9` enter time.
   - `*` clears current field.
   - `#` confirms and starts cooking.
   - During cooking:
     - Line 1 shows remaining time.
     - Keys: `4` Start/Resume, `5` Pause, `6` Stop.
     - Stop returns to mode menu.

4. **Grill Mode**
   - Similar flow to Micro mode, but without power display.
   - Time entry + Start / Pause / Stop behaviour identical.

5. **Convection Mode**
   - Step 1: Prompt **temperature entry** (up to 180 °C).
   - Step 2: After `#`, perform **pre–heating** with a countdown in seconds.
   - Step 3: Prompt for **time entry** and then run cooking countdown.
   - While cooking, expose the same 4/5/6 control keys as other modes.

6. **Start Mode (Quick Start)**
   - Start immediately with a default **30 second** timer.
   - Pressing `4` again during countdown adds **+30 seconds**.
   - Keys `5` and `6` pause and stop respectively.

7. **User Interface**
   - Implemented via **16x4 CLCD** and **matrix keypad**.
   - Consistent prompts, clear labels for keys, and countdown display.

8. **Interfaces**
   - No external comms interfaces – project is self–contained.
   - Uses on–board I/O lines for keypad, CLCD, fan and buzzer.

## Board / Jumper Settings

- The original RDD specifies a standard Emertxe training board configuration.
- In this repository, those details are abstracted behind simple macros in `main.h`
  so it can be adapted to multiple hardware or PICSimLab setups.

