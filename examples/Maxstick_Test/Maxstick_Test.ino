#include <Maxstick.h>

#if defined(ESP32)
  // ADC1 pins recommended so Wi-Fi does not interfere; SW uses a pull-up-capable GPIO
  Maxstick joystick(34, 35, 25);
#elif defined(ESP8266)
  // ESP8266 has one ADC pin (A0); swap axis wiring as needed
  Maxstick joystick(A0, A0, D2);
#else
  Maxstick joystick(A1, A2, 2); // X, Y, Switch pin
#endif

void setup() {
  Serial.begin(9600);
  joystick.start(true); // sample resting center on boot
}

void loop() {
  joystick.update();

  if (joystick.left) Serial.println("LEFT");
  if (joystick.right) Serial.println("RIGHT");
  if (joystick.forward) Serial.println("FORWARD");
  if (joystick.backward) Serial.println("BACKWARD");
  if (joystick.push) Serial.println("PUSH");

  delay(100);
}
