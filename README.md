# Microprocessors-Microcontrollers-Project
The implementation of a traffic light system for a two-road intersection on the XNUCLEO-F103RB board (STM32F103RB chip).

## Team Members
| No. | Full Name | Student ID |
| :---: | :--- | :---: |
| 1 | Vũ Quang Trung | 2453343 |
| 2 | Phạm Đình Thiên Tú | 2453388 |
| 3 | Tôn Thất Gia Huy | 2452408 |

## Task Assignment
- 1 member manages GitHub + Task 4 & 5
- 1 member handles Task 2
- 1 member handles Task 1 & 3
- Report & Demo: All members

| No. | Task | Assignee |
| :---: | :--- | :---: |
| 1 | Scheduler: all functions complete, `SCH_Update` is O(1), one-shot tasks supported | Huy |
| 2 | State machine design; sensible and safe transitions between modes | Tú |
| 3 | Traffic light functions: automatic, manual, timing adjustment | Huy |
| 4 | Supporting modules: software timer, button, DHT20, LCD | Trung |
| 5 | Code organization: hardware/software layer separation, naming conventions, commit history | Trung |
| 6 | Report and demo | All members |

## Project Structure
```text
Microprocessors-Microcontrollers-Project/
├── AUTOMATIC_MANUAL.drawio       # State diagram for Automatic & Manual modes and safe transitions
├── FSM.drawio                    # Overall Finite State Machine (FSM) mode-switching diagram
├── TUNING.drawio                 # State diagram for Timing Adjustment (Tuning) mode
├── PIN_MAPPING_TABLE.md          # Hardware pinout mapping between XNUCLEO-F103RB and peripherals
├── README.md                     # Project overview, structure, and build/flash instructions
└── firmware/                     # STM32CubeIDE firmware project
    ├── Project.ioc               # STM32CubeMX hardware & peripheral configuration
    └── Core/
        ├── Inc/
        │   ├── global.h          # Shared system states, button/timer indices, and duration variables
        │   ├── scheduler.h       # O(1) cooperative scheduler API
        │   ├── sch_port.h        # Critical section lock/unlock macros for scheduler
        │   ├── software_timer.h  # Software timer interface
        │   ├── button.h          # Debounced button & long-press interface
        │   ├── traffic_light.h   # Traffic light hardware abstraction interface
        │   ├── dht20.h           # DHT20 temperature & humidity sensor driver interface
        │   ├── lcd.h             # I2C 16x2 LCD driver & UI display helpers
        │   ├── fsm_automatic.h   # Automatic mode FSM interface
        │   ├── fsm_manual.h      # Manual mode FSM interface
        │   └── fsm_tuning.h      # Tuning mode FSM interface
        └── Src/
            ├── main.c            # System init, scheduler task registration, and dispatch loop
            ├── global.c          # Default durations and Red == Green + Amber validation
            ├── scheduler.c       # Delta-list O(1) cooperative scheduler implementation
            ├── software_timer.c  # Array-based 10 ms software timers
            ├── button.c          # 10 ms button scanning, debouncing, and auto-repeat
            ├── traffic_light.c   # 2-pin signal encoding (OFF/RED/GREEN/AMBER) for both roads
            ├── dht20.c           # Non-blocking DHT20 I2C read via one-shot scheduler task
            ├── lcd.c             # Auto-detect PCF8574/Grove I2C LCD driver and UI formatting
            ├── fsm_automatic.c   # Automatic traffic cycle & 1 s LCD countdown logic
            ├── fsm_manual.c      # Manual lane switching with Amber safety buffer
            └── fsm_tuning.c      # Duration tuning UI, LED blinking, and constraint checking
```

## Build & Flashing Instructions
1. Open **STM32CubeIDE**.
2. Go to **File → Open Projects from File System...** and select the `firmware/` directory.
3. Build the project by clicking the **Build** icon (or `Ctrl + B`).
4. Connect the **XNUCLEO-F103RB** board via USB (ST-Link).
5. Click **Run** (or `Ctrl + F11`) to flash the firmware onto the STM32F103RB MCU.

## Operation
- **BTN_1 (`PA8` / `D7`)**: Switch between **Automatic → Manual → Tuning (Red → Amber → Green) → Automatic**.
- **BTN_2 (`PA9` / `D8`)**: Switch lanes in Manual mode; increase duration in Tuning mode (supports hold-to-repeat).
- **BTN_3 (`PC7` / `D9`)**: Decrease duration in Tuning mode (supports hold-to-repeat).
- **BTN_4 (`PB6` / `D10`)**: Confirm & validate duration constraint (`Red == Green + Amber`) in Tuning mode.
- **BTN_USER (`PC13`)**: Emergency reset back to default Automatic mode (`Red = 5s, Green = 3s, Amber = 2s`).

## Clone Repository
```bash
git clone https://github.com/trun106/Microprocessors-Microcontrollers-Project.git
```

Or using SSH:
```bash
git clone git@github.com:trun106/Microprocessors-Microcontrollers-Project.git
```
