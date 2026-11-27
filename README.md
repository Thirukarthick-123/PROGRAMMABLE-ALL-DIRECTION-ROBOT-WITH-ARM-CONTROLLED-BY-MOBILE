# Programmable All-Direction Mecanum Rover with 6-Servo Robotic Arm

An Arduino UNO–based omnidirectional pick-and-place mobile robot combining a **4-wheel mecanum rover chassis** with a **6-servo articulated robotic arm and parallel-jaw gripper**. Controlled wirelessly over **Bluetooth SPP (`9600` baud)**, the rover supports 8-way planar and rotational motion, continuous manual joint jogging, and a **50-step waypoint record-and-playback sequencer** for repeatable pick-and-place tasks.

---

## Table of Contents

- [Project Overview](#project-overview)
- [Hardware Showcase](#hardware-showcase)
- [System Architecture & Bill of Materials](#system-architecture--bill-of-materials)
- [Circuit Diagram & Wiring Guide](#circuit-diagram--wiring-guide)
- [How It Works & Bluetooth Command Reference](#how-it-works--bluetooth-command-reference)
- [Setup, Upload & Usage Instructions](#setup-upload--usage-instructions)
- [Repository Structure & Diploma Report](#repository-structure--diploma-report)
- [License](#license)

---

## Project Overview

Stationary industrial robotic arms are restricted to a fixed reach envelope. This project mounts an articulated 6-servo robotic arm onto a 4-wheel mecanum mobile base so the entire manipulator can translate forward, backward, sideways, diagonally, or rotate in place before positioning its gripper.

### Key Capabilities

- **Omnidirectional Mecanum Drive**: Four independently driven DC geared motors (`AFMotor.h`, PWM speed `255`) allow forward/backward travel, lateral strafing, diagonal motion, and in-place rotation.
- **6-Servo Articulated Robotic Arm**: Driven over I2C (`0x40`) via a **PCA9685 16-channel 12-bit PWM servo driver** at `50 Hz`, ending in a parallel-jaw gripper.
- **Bluetooth Wireless Control**: Single-character ASCII serial protocol over an **HC-05 Bluetooth module** (`9600` baud on Arduino UNO hardware UART `D0`/`D1`), compatible with any standard Bluetooth serial terminal or custom Android app.
- **Record & Repeat Automation**: Stores up to **50 multi-joint arm poses** (`servo01SP[50]`–`servo06SP[50]`) on the fly and replays the saved trajectory in a continuous loop with pause, resume, and reset controls.

---

## Hardware Showcase

![Assembled Robotic Arm Rover Prototype](assets/rover_prototype.jpg)

*Assembled prototype on a dark wooden deck chassis with mecanum wheels (silver multi-spoke hubs and black angled rollers; front-left, front-right, and rear-left visible, with rear-right mounting bolts visible at the rear corner), a 3D-printed white turret base and red articulated arm links fitted with a white parallel-jaw gripper and external blue micro-servo, an onboard shrink-wrapped battery pack with balance lead, yellow XT60 connector, inline black rocker switch, and central control electronics stack.*

---

## System Architecture & Bill of Materials

### Block Diagram

The architecture below reflects the system block diagram from the [Diploma Project Synopsis](docs/project_report.pdf) (page 3):

```mermaid
flowchart LR
    BAT["Battery Pack<br/>(3S Li-Po ~12V)"] -->|7.4V–12V| SHIELD["L293D Motor Driver Shield<br/>(M1–M4)"]
    BAT --> REG["5V, 3A Voltage Regulator"]
    BAT --> UNO["Arduino UNO<br/>(ATmega328P)"]
    REG -->|5V, 3A Servo Rail| PCA["PCA9685 16-Channel<br/>12-Bit I2C PWM Driver"]
    APP["Android App /<br/>Bluetooth Terminal"] <-->|Bluetooth SPP| HC05["HC-05 Bluetooth Module<br/>(9600 baud)"]
    HC05 <-->|UART RX/TX| UNO
    UNO -->|Digital / Shift Reg| SHIELD
    SHIELD -->|4 Channels| DCM["4x DC Geared Motors<br/>+ Mecanum Wheels"]
    UNO -->|I2C SDA/SCL| PCA
    PCA -->|50 Hz PWM| SERVOS["6x Robotic Arm Servos<br/>(3x MG996R + 3x SG90)"]
```

### Verified Components (BOM)

Derived from the [firmware](firmware/robotic_arm_rover/robotic_arm_rover.ino), [circuit diagram](hardware/circuit_diagram.png), and [diploma synopsis](docs/project_report.pdf) (pages 5 & 7):

| Component | Qty | Role / Specification |
|---|---|---|
| **Arduino UNO (ATmega328P)** | 1 | Main microcontroller running serial command parser, drive logic, and step sequencer |
| **L293D Motor Driver Shield (v1)** | 1 | Stacks onto Arduino UNO; houses two L293D dual H-bridge ICs + 74HC595 shift register for 4 DC motor channels (`M1`–`M4`) |
| **PCA9685 16-Channel 12-Bit PWM Driver** | 1 | I2C (`0x40`) servo controller running at `50 Hz` |
| **HC-05 Bluetooth Module** | 1 | Wireless UART bridge at `9600` baud connected to Arduino UNO hardware `RX`/`TX` |
| **DC Geared Motors** | 4 | Drive motors for the four rover corners (`AF_DCMotor` channels `1`–`4`) |
| **Mecanum Wheels** | 4 | Omnidirectional roller wheels enabling strafe, diagonal, and rotational motion |
| **MG996R High-Torque Servos** | 3 | Arm primary axes — waist, shoulder, and elbow (per Diploma Synopsis p. 5) |
| **SG90 Micro Servos** | 3 | Arm distal axes — wrist, wrist pitch, and parallel-jaw gripper (per Diploma Synopsis p. 5) |
| **3S Li-Po Battery (~12V)** | 1 | Main power source (`7.4VDC to 12VDC` labeled on motor shield supply in schematic) |
| **5V, 3A Voltage Regulator** | 1 | Dedicated high-current `5V` supply for the 6 robotic arm servos |
| **Chassis, Arm Frame & Passives** | — | Wooden deck chassis, 3D-printed arm links and gripper, PCB/connectors, XT60 plug, rocker switch, resistors/capacitors/transistors |

> **Estimated Project Cost (2023–2024 Diploma Synopsis, p. 7):** Approximately `7000` (INR).

---

## Circuit Diagram & Wiring Guide

![Circuit Diagram](hardware/circuit_diagram.png)

### Verified Connections (Schematic vs. Firmware)

| Subsystem | `hardware/circuit_diagram.png` & Report p. 4 | Firmware (`robotic_arm_rover.ino`) |
|---|---|---|
| **Motor Shield ↔ Arduino UNO** | L293D Motor Driver Shield v1 stacked directly onto Arduino UNO | Uses `<AFMotor.h>` (`motor1(1)` through `motor4(4)`) |
| **4× DC Motors** | Connected to the 4 outer motor pairs on the shield's left/right terminal blocks | `motor1(1)`–`motor4(4)`, `Speed = 255` |
| **Motor Shield Power** | `External power (7.4VDC to 12VDC)` wired to the bottom-left 2-pin `EXT_PWR` block | — |
| **PCA9685 ↔ Arduino UNO (I2C)** | `SDA` → `A4`, `SCL` → `A5`, `GND` → `GND`, `VCC` → `5V` (see rail warning below); `OE` unconnected | `<Adafruit_PWMServoDriver.h>` default address `0x40`, `27 MHz` osc, `50 Hz` PWM |
| **PCA9685 Servo Power** | `External power supply (5v, 3A)` connected to the PCA9685 top green screw terminal | — |
| **6× Arm Servos** | Drawn on PCA9685 channels **`0, 1, 2, 3, 4, 5`** | Driven on PCA9685 channels **`12, 5, 1, 3, 4, 10`** |
| **HC-05 Bluetooth** | *Omitted from `circuit_diagram.png`*; shown on Arduino `RX`/`TX` in Report p. 4 | Hardware `Serial.begin(9600)` on Arduino UNO `D0` (RX) / `D1` (TX) |

### Builder Warnings & Verified Discrepancies

Review these documented differences across the original schematic, report, and firmware before powering hardware:

1. **PCA9685 Channel Mapping Mismatch (`0–5` vs. `12, 5, 1, 3, 4, 10`)**:
   `hardware/circuit_diagram.png` (and Report p. 4) illustrates the 6 servos plugged into contiguous channels `0` through `5`, whereas `robotic_arm_rover.ino` explicitly drives channels **`12, 5, 1, 3, 4, 10`** (`setup()` lines 30–41 and `loop()`/`runSteps()`). Plug your servos into channels `12, 5, 1, 3, 4, 10` or update the channel numbers in the `.ino` file to match your wiring.
2. **Unlabeled Joint-to-Channel Assignment**:
   The firmware names the six axes `servo1` through `servo6` without comments indicating which physical joint (waist, shoulder, elbow, wrist, wrist pitch, gripper) maps to each channel. Verify each servo individually before attaching mechanical linkages.
3. **HC-05 Bluetooth Module Omitted from `circuit_diagram.png`**:
   The standalone PNG schematic omits the HC-05 module, even though the firmware reads `Serial` at `9600` baud and Report p. 4 shows the HC-05 connected to the UNO `RX`/`TX` pins (`D0`/`D1`). Wire `HC-05 TXD → Arduino D0 (RX)`, `HC-05 RXD → Arduino D1 (TX)` (with logic-level shifting if required by your HC-05 breakout), `VCC → 5V`, and `GND → GND`.
4. **Inverted Wire Colors on Shield `EXT_PWR`**:
   In `hardware/circuit_diagram.png`, a **black** wire is drawn to the left screw (`+M`) and a **red** wire to the right screw (`GND`). Always follow the **PCB silkscreen (`+M` and `GND`)** rather than the diagram's wire colors to avoid reverse-polarity damage.
5. **Keep PCA9685 `VCC` and `V+` Separate**:
   `hardware/circuit_diagram.png` bridges both `VCC` and `V+` on the PCA9685 side header to the Arduino `5V` pin while also connecting an external `5V, 3A` supply to the top green screw terminal. To prevent two `5V` regulators from fighting and to keep high servo currents off the Arduino board, connect **`VCC` only** to Arduino `5V` (for I2C logic), power **`V+` exclusively** from the external `5V, 3A` supply, and tie all grounds (`GND`) together.
6. **Motor Driver Count & Typo in Report**:
   Report p. 5 refers to `"four l239d motor drivers"` (`L239D` is a typo for `L293D`). The actual design uses **1× L293D Motor Driver Shield v1**, which contains two L293D dual H-bridge ICs providing four motor channels (`M1`–`M4`).
7. **Arm DOF Description in Report**:
   Report p. 2 describes a `"4 DOF robotic arm"`, while Report p. 5 specifies a `"5 degree of freedom robotic arm"` using 6 servos (`3× MG996R` + `3× SG90` — 5 arm axes plus 1 gripper axis).
8. **Battery Voltage Divider & `<11V` LED Not Implemented**:
   Report p. 5 mentions a voltage divider and LED to warn when the 3S Li-Po drops below `11V`, but neither the circuit diagrams nor `robotic_arm_rover.ino` include voltage-monitoring wiring or `analogRead()` / LED code.

---

## How It Works & Bluetooth Command Reference

The firmware initializes `Serial` at **`9600` baud**, configures the PCA9685 at **`50 Hz`** (`SERVO_FREQ`), sets all four DC motors to `Speed = 255`, and moves the six servos to their startup PWM tick positions. In `loop()`, each received ASCII byte updates `alpha` and dispatches either a rover motion command, a continuous servo-jog loop, or a waypoint sequencer action.

### Mecanum Rover Kinematics (`motor1`–`motor4`)

| Command | Motion | `motor1` | `motor2` | `motor3` | `motor4` |
|---|---|---|---|---|---|
| `z` | Forward | `FORWARD` | `FORWARD` | `FORWARD` | `FORWARD` |
| `o` | Backward | `BACKWARD` | `BACKWARD` | `BACKWARD` | `BACKWARD` |
| `m` | Strafe Left | `FORWARD` | `BACKWARD` | `FORWARD` | `BACKWARD` |
| `r` | Strafe Right | `BACKWARD` | `FORWARD` | `BACKWARD` | `FORWARD` |
| `A` | Rotate Right | `FORWARD` | `FORWARD` | `BACKWARD` | `BACKWARD` |
| `B` | Rotate Left | `BACKWARD` | `BACKWARD` | `FORWARD` | `FORWARD` |
| `q` | Diagonal Forward-Left | `FORWARD` | `RELEASE` | `FORWARD` | `RELEASE` |
| `w` | Diagonal Forward-Right | `RELEASE` | `FORWARD` | `RELEASE` | `FORWARD` |
| `v` | Diagonal Backward-Left | `RELEASE` | `BACKWARD` | `RELEASE` | `BACKWARD` |
| `x` | Diagonal Backward-Right | `BACKWARD` | `RELEASE` | `BACKWARD` | `RELEASE` |
| `s` | Stop All Motors | `RELEASE` | `RELEASE` | `RELEASE` | `RELEASE` |

### Robotic Arm Channels, Startup Positions & Continuous Jogging

Servo positions are stored and written as **raw 12-bit PCA9685 off-tick values** (`0–4095` at `50 Hz`, rather than degrees). When a jog command (`a`–`l`) is received, the firmware enters a `while (alpha == '<cmd>')` loop, incrementing or decrementing the active servo's tick counter by `1` every `speedDelay = 20` ms until another serial byte (typically `'s'`) arrives.

| Servo Variable | PCA9685 Channel | Startup PWM Tick | Increment (`+1`) | Decrement (`-1`) |
|---|---|---|---|---|
| `servo1` (`servo1PPos`) | `12` | `320` | `a` | `b` |
| `servo2` (`servo2PPos`) | `5` | `300` | `c` | `d` |
| `servo3` (`servo3PPos`) | `1` | `120` | `e` | `f` |
| `servo4` (`servo4PPos`) | `3` | `95` | `g` | `h` |
| `servo5` (`servo5PPos`) | `4` | `60` | `i` | `j` |
| `servo6` (`servo6PPos`) | `10` | `110` | `k` | `l` |

### Waypoint Record & Playback State Machine

| Command | Action | Behavior in `robotic_arm_rover.ino` |
|---|---|---|
| `u` | **Save Waypoint** | Captures `servo1PPos`–`servo6PPos` into `servo01SP[index]`–`servo06SP[index]`, increments `index`, sets `alpha = 's'` |
| `n` | **Run / Resume Playback** | Calls `runSteps()`, interpolating sequentially from step `0` to `index - 2` in a continuous `while (command != 't')` loop |
| `p` | **Pause Playback** | Polled inside `runSteps()`; pauses in place until `'n'` (resume) or `'t'` (reset) is received |
| `t` | **Stop & Clear Program** | Exits `runSteps()`, stops all DC motors, zeroes `servo01SP`–`servo06SP` via `memset`, and resets `index = 0` |
| `y` | **Unassigned (No-Op)** | Accepted into `alpha` at lines 128–130, but no handler is implemented |

### Known Firmware Quirks & Edge Cases

The original `.ino` sketch is preserved verbatim for authenticity. Keep these verified code behaviors in mind when operating or extending the firmware:

- **Do not send `'n'` before saving at least 2 waypoints (`index >= 2`)**: `runSteps()` loops `for (int i = 0; i <= index - 2; i++)` and polls `Serial` *inside* that `for` loop. If `index < 2`, the `for` loop executes zero times and `while (command != 't')` spins forever without reading `Serial`, requiring a board reset.
- **50-step array limit has no bounds guard**: `servo01SP`–`servo06SP` hold `50` integers each (`0`–`49`), and `'u'` increments `index++` without checking `index < 50`.
- **No servo min/max tick clamping**: Continuous jog loops (`a`–`l`) will keep incrementing or decrementing `servoNPPos` past mechanical end-stops unless the operator releases/sends `'s'` in time.
- **Sequential playback & deferred pause/reset**: Within each step `i`, `runSteps()` moves servos `1` through `6` one after another rather than simultaneously, and polls `'p'`/`'t'` only at the top of each step `i` (breaking from pause with `'t'` also completes the active step before returning to `loop()`). Additionally, `servo1PPos`–`servo6PPos` are not updated to the final replayed step on exit.
- **Jog-exit byte behavior**: Sending a non-`'s'` command directly while inside a servo jog loop exits that `while` loop without immediately executing the new command until the next character arrives (intended for a press-and-release controller that sends `'s'` on button release).
- **Mobile app availability**: The Diploma Synopsis describes a custom MIT App Inventor Android app with keypad/slider controls, but no `.aia` or `.apk` file is included in this repository, and the firmware expects single-byte ASCII commands rather than slider angle strings. Any Android/desktop Bluetooth SPP terminal configured at `9600` baud can control the robot directly.

---

## Setup, Upload & Usage Instructions

### 1. Required Software & Libraries

1. Install the **Arduino IDE** (1.8.x or 2.x) or `arduino-cli`.
2. Open `firmware/robotic_arm_rover/robotic_arm_rover.ino` (the parent folder name matches the `.ino` filename as required by Arduino IDE).
3. Install these two libraries from **Library Manager**:
   - **Adafruit PWM Servo Driver Library** (`<Adafruit_PWMServoDriver.h>`)
   - **Adafruit Motor Shield library** (v1, `<AFMotor.h>` — *not* the v2 I2C Motor Shield library)
4. Select **Board: `Arduino Uno`** and your USB serial port.

### 2. Uploading Firmware (Critical HC-05 Warning)

> **IMPORTANT:** Disconnect the HC-05 Bluetooth module from Arduino UNO pins **`D0` (RX) and `D1` (TX)** before uploading over USB. Leaving the Bluetooth module connected to hardware UART will interfere with the USB-to-serial bootloader and cause upload failures. Reconnect `D0`/`D1` after the upload finishes.

### 3. Pre-Power Hardware & Calibration Checks

1. Verify `EXT_PWR` polarity on the L293D shield (`+M` and `GND` silkscreen) before connecting the `7.4V–12V` / `3S Li-Po` battery.
2. Confirm the PCA9685 `VCC` pin goes to Arduino `5V` (logic) while `V+` comes strictly from the external `5V, 3A` regulator (common `GND`).
3. Confirm your 6 servos are connected to PCA9685 channels **`12, 5, 1, 3, 4, 10`** (or update the code) and test startup positions (`320, 300, 120, 95, 60, 110`) with linkages clear of obstructions.
4. Check wheel spin directions (`M1`–`M4`) and mecanum roller orientation so strafe and diagonal commands match physical motion.

### 4. Operating Walkthrough

1. Power on the rover and pair with the **HC-05** Bluetooth module (`9600` baud).
2. **Drive the rover**: Send `z` (forward), `o` (back), `m`/`r` (strafe), `q`/`w`/`v`/`x` (diagonals), `A`/`B` (rotate), and `s` (stop).
3. **Position the arm**: Send a servo jog character (`a`–`l`) to move an axis, then send `s` to stop jogging at the desired pose.
4. **Record & replay a sequence**:
   - Jog to Pose 1 and send `u` to save.
   - Jog to Pose 2 (and up to 50 poses total) and send `u` at each waypoint.
   - Send `n` to loop the saved sequence (`>= 2` saved poses required).
   - Send `p` to pause playback (`n` to resume), or `t` to stop and clear all stored waypoints.

---

## Repository Structure & Diploma Report

```text
.
├── .gitignore                                # Ignores Arduino build artifacts, IDE/editor & OS files
├── LICENSE                                   # MIT License
├── README.md                                 # Project documentation & builder guide
├── assets/
│   └── rover_prototype.jpg                   # Assembled rover & 3D-printed arm prototype photo
├── docs/
│   └── project_report.pdf                    # Original 8-page Diploma Synopsis (2023–2024)
├── firmware/
│   └── robotic_arm_rover/
│       └── robotic_arm_rover.ino             # Original 486-line Arduino sketch (Arduino IDE ready)
└── hardware/
    └── circuit_diagram.png                   # Original hardware wiring schematic
```

### Diploma Synopsis Reference

The preserved academic document at [`docs/project_report.pdf`](docs/project_report.pdf) is an 8-page **Diploma in Electrical and Electronics Engineering Synopsis (2023–2024)** titled *"Programmable All Direction Robot with Arm Controlled by Mobile"*, containing:

- **Page 1**: Synopsis cover page
- **Page 2**: Abstract (problem statement, mobile pick-and-place concept, operating modes)
- **Page 3**: System Block Diagram
- **Page 4**: Full Circuit Diagram (including the HC-05 Bluetooth module connection)
- **Pages 5–6**: Circuit Description (drive motors, HC-05 + MIT App Inventor concept, 3S Li-Po & 5V 3A power notes, MG996R/SG90 arm breakdown, save/reset operation)
- **Page 7**: Component List & Approximate Cost Estimate (`7000`)

*Based on a 2023–2024 Diploma in Electrical and Electronics Engineering project by T. Thirukarthick.*

---

## License

This project is released under the **MIT License** — see [`LICENSE`](LICENSE) for full terms.
