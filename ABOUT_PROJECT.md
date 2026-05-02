# 🏎️ PIS Project — Arduino LED Strip Racing Game

## Project Overview

This is a **two-player LED strip racing game** built on the Arduino platform. Players compete by rapidly pressing physical push-buttons to accelerate their "cars" (represented as colored LEDs) around a 120-LED NeoPixel strip track. The game incorporates realistic racing mechanics such as **inclines**, **banked turns**, a **Red Light / Green Light penalty system**, lap counting, and a win celebration sequence.

---

## How It Works

### Core Concept

The LED strip acts as a circular race track. Each player controls a 3-LED-wide car that moves along the strip. Players press their buttons repeatedly to accelerate. The first player to complete **8 laps** wins the race.

### Game Flow

```
Power On → Setup Pins & LED Strip
       ↓
   Main Loop (repeats every ~10ms)
       ├── Toggle Red/Green light at random intervals
       ├── Read player button presses
       │     ├── Green Light → Accelerate
       │     └── Red Light → PENALTY (freeze for 2 seconds)
       ├── Apply friction (gradual slowdown)
       ├── Apply incline drag (slow zones)
       ├── Apply banked turn braking (speed-limited zone)
       ├── Update positions
       ├── Draw track zones (inclines, turn)
       ├── Draw player cars (blink if penalized)
       ├── Check lap completion
       └── Check win condition → Celebrate → Reset
```

---

## Hardware Components Used

| # | Component | Quantity | Pin / Connection | Purpose |
|---|-----------|----------|------------------|---------|
| 1 | **Arduino Board** (Uno / Nano / Mega) | 1 | — | Main microcontroller running the game logic |
| 2 | **WS2812B NeoPixel LED Strip** | 1 (120 LEDs) | **A0** (data) | Race track display — shows cars, zones, and winner effects |
| 3 | **Push Button (Player 1)** | 1 | **D7** (INPUT_PULLUP) | Accelerates Player 1's car |
| 4 | **Push Button (Player 2)** | 1 | **D6** (INPUT_PULLUP) | Accelerates Player 2's car |
| 5 | **Buzzer / Speaker** | 1 | **D3** (tone output) | Audio feedback — lap beeps, penalties, and win jingle |
| 6 | **Bulb / LED Indicator** | 1 | **D4** (digital out) | Visual Red Light indicator (ON = red light active) |
| 7 | **Resistors** (if needed) | as required | — | Pull-down/current-limiting for buttons and LEDs |
| 8 | **Jumper Wires** | multiple | — | Connections between components |
| 9 | **Breadboard** | 1 | — | Prototyping connections |
| 10 | **5V Power Supply** | 1 | — | Powers the NeoPixel strip (120 LEDs can draw significant current) |

---

## Software / Libraries Used

| Library | Version | Purpose |
|---------|---------|---------|
| **Adafruit_NeoPixel** | latest | Controls WS2812B individually-addressable RGB LED strip |
| **Arduino Core** (built-in) | — | `tone()`, `digitalRead()`, `millis()`, `pinMode()`, `Serial` |

---

## Pin Configuration Summary

| Arduino Pin | Type | Connected To |
|-------------|------|--------------|
| **A0** | Analog (used as digital) | NeoPixel LED Strip data line |
| **D3** | Digital Output | Buzzer / Speaker (PWM tone) |
| **D4** | Digital Output | Red Light Bulb / LED indicator |
| **D6** | Digital Input (PULLUP) | Player 2 push button |
| **D7** | Digital Input (PULLUP) | Player 1 push button |

---

## Game Mechanics — Detailed Breakdown

### 1. Player Movement & Acceleration
- Each button press adds **0.25** units of speed (`ACEL = 0.25`).
- Speed is reduced each frame by a **friction factor** of **1.5%** (`kf = 0.015`), simulating gradual deceleration.
- Players must keep pressing to maintain and increase speed.
- A **debounce flag** (`flag_sw1`, `flag_sw2`) ensures each press is registered only once per press-release cycle.

### 2. Red Light / Green Light System
- The light alternates randomly:
  - **Green phase**: lasts **4–7 seconds** — players can accelerate freely.
  - **Red phase**: lasts **2–4 seconds** — pressing the button triggers a **penalty**.
- The external **bulb on pin D4** turns ON during red light, OFF during green.
- A short **tone** signals each phase change.

### 3. Penalty System
- If a player presses their button during a **red light**, they receive a **2-second freeze** penalty.
- During penalty:
  - Speed is forced to **0**.
  - The player's car **blinks** on/off (200ms interval) to visually indicate the penalty.
- After the penalty timer expires, the player can resume racing.

### 4. Incline Zones (Slow Zones)
- Two incline sections are defined on the track:
  - **Incline 1**: LEDs 30–35
  - **Incline 2**: LEDs 80–85
- When a player's car enters an incline, a **drag force** of **0.05** is subtracted from their speed each frame.
- Incline zones are displayed as **red LEDs** on the strip.

### 5. Banked Turn (Speed-Limited Zone)
- A banked turn exists at LEDs **14–21**.
- If a player's speed exceeds the **ideal safe speed** of **1.5**, excess speed is progressively reduced by a **braking factor** of **12%** (`turnStrength = 0.12`).
- Players traveling at or below the ideal speed are not affected.
- The banked turn zone is displayed as **blue LEDs** on the strip.

### 6. Lap Counting & Win Condition
- The track is a **120-LED circular loop** — completing one full loop = 1 lap.
- A **beep** sounds each time a player completes a lap.
- The first player to complete **8 laps** (`loop_max = 8`) wins.
- **Win celebration**:
  - The entire strip lights up in the winner's color.
  - A victory tone plays for 800ms.
  - After a 3-second pause, the game resets automatically.

### 7. Visual Representation

| Element | LED Color |
|---------|-----------|
| Player 1 Car | **Magenta** (255, 0, 255) |
| Player 2 Car | **Cyan** (0, 255, 255) |
| Banked Turn Zone | **Blue** (0, 0, 255) |
| Incline Zones | **Red** (255, 0, 0) |
| Empty Track | **Off** (0, 0, 0) |
| Player 1 Wins | Full strip **Magenta** |
| Player 2 Wins | Full strip **Cyan** |

---

## Code Structure

```
PIS_Project/
└── PIS_Project.ino          # Main Arduino sketch (single file)
```

### Code Sections

| Section | Lines | Description |
|---------|-------|-------------|
| **Includes & Config** | 1–11 | Library import, pin definitions, NeoPixel initialization |
| **Game Variables** | 13–25 | Speed, distance, lap counters, acceleration & friction constants |
| **Red Light System** | 27–31 | Red/green light toggle state and timing |
| **Penalty System** | 33–35 | Penalty flags and timers for both players |
| **Blink System** | 37–40 | Blinking animation state for penalized players |
| **Incline Config** | 42–49 | Incline zone positions and drag force |
| **Banked Turn Config** | 51–56 | Turn zone position, ideal speed, and braking strength |
| **setup()** | 59–70 | Hardware initialization (LEDs, pins, serial) |
| **loop()** | 73–247 | Main game loop — input, physics, rendering, win check |
| **resetGame()** | 250–259 | Resets all game state for a new round |

---

## Key Constants Reference

| Constant | Value | Meaning |
|----------|-------|---------|
| `MAXLED` | 120 | Total LEDs on the strip |
| `ACEL` | 0.25 | Speed boost per button press |
| `kf` | 0.015 | Friction coefficient (1.5% speed loss/frame) |
| `loop_max` | 8 | Laps required to win |
| `inclineForce` | 0.05 | Speed reduction per frame on inclines |
| `idealSpeed` | 1.5 | Maximum safe speed through the banked turn |
| `turnStrength` | 0.12 | Braking intensity for exceeding turn speed |
| `penaltyTime` | 2000 ms | Duration of red-light penalty freeze |
| `blinkInterval` | 200 ms | Blink toggle rate for penalized cars |

---

## Circuit Diagram (Conceptual)

```
                    ┌──────────────────┐
                    │   Arduino Board  │
                    │                  │
  [Player 1 BTN]───┤ D7          A0  ├───► NeoPixel Strip (120 LEDs)
  [Player 2 BTN]───┤ D6               │       DATA IN
                    │              5V ├───► NeoPixel VCC
                    │             GND ├───► NeoPixel GND
     [Buzzer]──────┤ D3               │
     [Red Bulb]────┤ D4               │
                    │                  │
                    └──────────────────┘
```

> **Note**: The NeoPixel strip (120 LEDs) can draw up to ~7.2A at full white brightness. Use an external 5V power supply for the strip, sharing a common ground with the Arduino.

---

## How to Upload & Run

1. **Install Arduino IDE** (v1.8+ or v2.x).
2. **Install the Adafruit NeoPixel library**:
   - Open Arduino IDE → *Sketch* → *Include Library* → *Manage Libraries...*
   - Search for **"Adafruit NeoPixel"** and install it.
3. **Connect the hardware** as per the pin configuration table above.
4. **Open** `PIS_Project.ino` in the Arduino IDE.
5. **Select your board** (e.g., Arduino Uno) and the correct COM port.
6. **Upload** the sketch.
7. **Play!** — Press the buttons to race.

---

## Summary

| Aspect | Detail |
|--------|--------|
| **Platform** | Arduino (AVR) |
| **Language** | C/C++ (Arduino) |
| **Players** | 2 |
| **Track** | 120 WS2812B NeoPixel LEDs (circular) |
| **Input** | 2 × Push buttons |
| **Output** | LED strip + Buzzer + Red Light indicator |
| **Win Condition** | First to 8 laps |
| **Special Mechanics** | Red/Green light penalty, inclines, banked turn |
