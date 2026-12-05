<div align="center">

# Maxstick

*Lightweight, dependency-free **2-axis analog thumbstick + switch** library for Arduino, RP2040, and ESP32.*

[![Platform](https://img.shields.io/badge/Platform-Arduino%20%7C%20RP2040%20%7C%20ESP32-00979D?style=for-the-badge&logo=arduino&logoColor=white)](Maxstick.h)
[![Version](https://img.shields.io/badge/Version-1.1.0-blue?style=for-the-badge)](library.properties)
[![License](https://img.shields.io/badge/License-All%20Rights%20Reserved-red?style=for-the-badge)](LICENSE)

[TL;DR](#tldr) • [Features](#features) • [Pipeline Flow](#signal-pipeline) • [Wiring](#wiring) • [Quickstart](#quickstart) • [API Reference](#api-reference) • [License](#license)

</div>

---

## TL;DR

**Maxstick** turns raw `analogRead()` + switch inputs from 2-axis thumbstick modules into debounced directional booleans (`left`, `right`, `forward`, `backward`, `push`) with automatic board ADC scaling and resting-center calibration.

- **Board-aware defaults**: Automatically configures 10-bit midpoints (`512`) on AVR/RP2040 and 12-bit midpoints (`2048`) on ESP32 (`ARDUINO_ARCH_ESP32`).
- **Drift-resistant rest center**: Call `joystick.start(true)` or `joystick.calibrate()` to sample ambient neutral offsets automatically, or override via `setCalibration(midX, midY, deadzone)`.
- **Zero external dependencies**: Single header [`Maxstick.h`](Maxstick.h) ready for Arduino IDE / PlatformIO.

---

## Features

- Direct boolean directional flags: `left`, `right`, `forward`, `backward`, and `push`
- 10-bit (`0–1023`, center `512`) & ESP32 12-bit (`0–4095`, center `2048`) automatic defaults
- Runtime multi-sample ambient calibration via `calibrate(samples)`
- Configurable deadzone window via `setCalibration(midX, midY, deadzone)`
- Safe `end()` teardown that resets all directional state flags cleanly

---

## Signal Pipeline

```mermaid
flowchart LR
    VRx["Analog VRx / VRy + SW Switch"] --> Start{"start(autoCal)"}
    Start -->|"autoCal = true"| Cal["calibrate(8): average rest X/Y"]
    Start -->|"autoCal = false"| Def["Use 10-bit (512) or ESP32 12-bit (2048)"]
    Cal --> Update["update()"]
    Def --> Update
    Update --> Dz{"Delta > deadzone?"}
    Dz -->|"Yes"| Dir["Set left / right / forward / backward + push"]
    Dz -->|"No"| Neutral["Hold neutral flags false"]
```

---

## Wiring

| Joystick Pin | Arduino UNO / XIAO RP2040 | ESP32 (ADC1 Example) | Notes |
| :--- | :--- | :--- | :--- |
| `VCC` | `5V` (or `3.3V` on 3.3V MCUs) | `3.3V` | Match logic level of MCU ADC |
| `GND` | `GND` | `GND` | Common ground |
| `VRx` | `A1` | `GPIO 34` | Input-only ADC1 channel on ESP32 |
| `VRy` | `A2` | `GPIO 35` | Input-only ADC1 channel on ESP32 |
| `SW` | `D2` (`INPUT_PULLUP`) | `GPIO 25` (`INPUT_PULLUP`) | ESP32 GPIOs `34–39` lack internal pull-ups |

---

## Quickstart

```bash
git clone https://github.com/Vikalp-Sharma/Maxstick.git
```

Copy `Maxstick/` into `~/Documents/Arduino/libraries/Maxstick/` and run [`examples/Maxstick_Test/Maxstick_Test.ino`](examples/Maxstick_Test/Maxstick_Test.ino):

```cpp
#include <Maxstick.h>

Maxstick joystick(A1, A2, 2); // X, Y, Switch pin

void setup() {
  Serial.begin(9600);
  joystick.start(true); // Sample resting neutral center at boot
}

void loop() {
  joystick.update();

  if (joystick.left)     Serial.println("LEFT");
  if (joystick.right)    Serial.println("RIGHT");
  if (joystick.forward)  Serial.println("FORWARD");
  if (joystick.backward) Serial.println("BACKWARD");
  if (joystick.push)     Serial.println("PUSH");

  delay(100);
}
```

---

## API Reference

| Method / Field | Description |
| :--- | :--- |
| `Maxstick(x, y, sw)` | Construct controller with analog X/Y pins and digital switch pin |
| `start(bool autoCalibrate = false)` | Configure pins (`INPUT` / `INPUT_PULLUP`), activate reading, optionally auto-calibrate |
| `calibrate(uint8_t samples = 8)` | Sample current resting `X` / `Y` analog values as neutral center |
| `setCalibration(midX, midY, dz)` | Manually configure axis center and deadzone |
| `update()` | Poll analog axes & switch and refresh directional flags |
| `end()` | Deactivate polling and reset all directional flags |

---

## Repository Structure

```text
Maxstick/
├── Maxstick.h                        # Header-only joystick library
├── examples/Maxstick_Test/
│   └── Maxstick_Test.ino             # Portable Arduino / ESP32 test sketch
├── keywords.txt                      # Arduino IDE syntax highlighting
├── library.properties                # Library metadata (v1.1.0)
├── README.md                         # Documentation
└── LICENSE                           # Proprietary All-Rights-Reserved license
```

---

## License

Copyright (c) 2026 Vikalp Sharma. **All Rights Reserved.**  
Strict No-Copy Proprietary License — copying, redistribution, modification, or derivative use is strictly prohibited without prior written permission. See [`LICENSE`](LICENSE).
