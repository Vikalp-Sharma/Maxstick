#ifndef MAXSTICK_H
#define MAXSTICK_H

#include <Arduino.h>

class Maxstick {
public:
  int xPin, yPin, swPin;
  int centerX, centerY, deadzone;
  bool left, right, forward, backward, push;
  bool active;

  Maxstick(int x, int y, int sw)
    : xPin(x),
      yPin(y),
      swPin(sw),
#if defined(ESP32)
      centerX(2048),
      centerY(2048),
      deadzone(320),
#else
      centerX(512),
      centerY(512),
      deadzone(80),
#endif
      left(false),
      right(false),
      forward(false),
      backward(false),
      push(false),
      active(false) {}

  void setCalibration(int midX, int midY, int dz) {
    centerX = midX;
    centerY = midY;
    deadzone = (dz < 0) ? 0 : dz;
  }

  void calibrate(uint8_t samples = 8) {
    if (samples == 0) samples = 1;
    long sumX = 0, sumY = 0;
    for (uint8_t i = 0; i < samples; i++) {
      sumX += analogRead(xPin);
      sumY += analogRead(yPin);
      delay(2);
    }
    centerX = (int)(sumX / samples);
    centerY = (int)(sumY / samples);
  }

  void start(bool autoCalibrate = false) {
    pinMode(xPin, INPUT);
    pinMode(yPin, INPUT);
    pinMode(swPin, INPUT_PULLUP);
    active = true;
    if (autoCalibrate) {
      calibrate();
    }
  }

  void end() {
    active = false;
    left = right = forward = backward = push = false;
  }

  void update() {
    if (!active) return;

    int xVal = analogRead(xPin);
    int yVal = analogRead(yPin);
    int swVal = digitalRead(swPin);

    left = (xVal < centerX - deadzone);
    right = (xVal > centerX + deadzone);
    backward = (yVal < centerY - deadzone);
    forward = (yVal > centerY + deadzone);
    push = (swVal == LOW);
  }
};

#endif
