# Maxstick

[![Platform](https://img.shields.io/badge/Platform-Arduino%20%7C%20RP2040%20%7C%20ESP32-00979D?style=for-the-badge&logo=arduino)](#)
[![Version](https://img.shields.io/badge/Version-1.1.0-blue?style=for-the-badge)](#)
[![License](https://img.shields.io/badge/License-All%20Rights%20Reserved-red?style=for-the-badge)](LICENSE)

A lightweight, dependency-free Arduino C++ library for reading 2-axis analog thumbsticks (`X`, `Y`) and push switches (`SW`) with automatic center calibration, deadzone filtering, and 10-bit/12-bit ADC support.

---

## Features

- Directional booleans: `left`, `right`, `forward`, `backward`, and `push`
- Board-aware ADC defaults (`10-bit` mid `512` on AVR/RP2040; `12-bit` mid `2048` on ESP32)
- Optional rest-position auto-calibration via `start(true)` or `calibrate()`
- Custom threshold override via `setCalibration(midX, midY, deadzone)`
- Safe `end()` teardown resetting directional flags

---

## Wiring

| Joystick Module Pin | Arduino UNO / RP2040 | ESP32 (ADC1 example) |
|---|---|---|
| `VCC` | `5V` (or `3.3V` on 3.3V MCUs) | `3.3V` |
| `GND` | `GND` | `GND` |
| `VRx` | `A1` | `GPIO 34` (input-only ADC1) |
| `VRy` | `A2` | `GPIO 35` (input-only ADC1) |
| `SW` | `D2` (`INPUT_PULLUP`) | `GPIO 25` (`INPUT_PULLUP`) |

> Note: On ESP32, GPIOs `34–39` do not have internal pull-up resistors, so connect `SW` to a pull-up-capable GPIO or wire an external 10kΩ pull-up resistor.

---

## Quick Start

```cpp
#include <Maxstick.h>

Maxstick joystick(A1, A2, 2); // X, Y, Switch pin

void setup() {
  Serial.begin(9600);
  joystick.start(true); // auto-calibrate center position at boot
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
|---|---|
| `Maxstick(x, y, sw)` | Construct controller with analog X/Y pins and digital switch pin |
| `start(bool autoCalibrate = false)` | Initialize pin modes, activate reading, optionally sample center |
| `calibrate(uint8_t samples = 8)` | Sample current resting `X`/`Y` analog values as neutral center |
| `setCalibration(midX, midY, dz)` | Manually configure axis center and deadzone |
| `update()` | Poll pins and update `left`, `right`, `forward`, `backward`, `push` |
| `end()` | Deactivate polling and reset directional state flags |

---

## License

Copyright (c) 2026 Vikalp Sharma. **All Rights Reserved.**  
Strict No-Copy Proprietary License — copying, redistribution, modification, or derivative use is strictly prohibited without prior written permission. See [`LICENSE`](LICENSE).
