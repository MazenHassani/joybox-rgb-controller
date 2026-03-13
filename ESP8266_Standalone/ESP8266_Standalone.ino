/*
 * JoyBox ESP8266 Standalone Sketch
 * ---------------------------------
 * Blynk joystick (V1) controls a 4-wheel robot via L298N motor driver.
 * DHT11 sensor reads temperature (V3) and humidity (V2) and reports to Blynk.
 * Water pump on D6 is turned on at startup (active-HIGH relay).
 *
 * Copy config.h and fill in your Blynk token and WiFi credentials before flashing.
 */

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <dht.h>

#include "config.h"

dht DHT;

// --- Motor helpers ---

void forward() {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, HIGH);
}

void backward() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  digitalWrite(PIN_IN3, HIGH);
  digitalWrite(PIN_IN4, LOW);
}

void left() {
  digitalWrite(PIN_IN1, HIGH);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_IN3, HIGH);
  digitalWrite(PIN_IN4, LOW);
}

void right() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, HIGH);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, HIGH);
}

void Stop() {
  digitalWrite(PIN_IN1, LOW);
  digitalWrite(PIN_IN2, LOW);
  digitalWrite(PIN_IN3, LOW);
  digitalWrite(PIN_IN4, LOW);
}

// --- Blynk joystick (V1) ---
// Joystick reports x and y in range 0–1023; centre is ~512.
// Zones:
//   Forward  — x: 255–768,    y: 0–255      (joystick pushed up)
//   Backward — x: 255–768,    y: 768–1024   (joystick pushed down)
//   Left     — x: 768–1024,   y: 255–768    (joystick pushed right → left motor forward)
//   Right    — x: 0–255,      y: 255–768    (joystick pushed left  → right motor forward)
//   Stop     — everything else (centre/diagonal)

BLYNK_WRITE(VPIN_JOYSTICK) {
  int x = param[0].asInt();
  int y = param[1].asInt();

  if      (x > 255 && x < 768 && y > 768 && y < 1024) backward();
  else if (x > 255 && x < 768 && y >= 0  && y < 255)  forward();
  else if (x > 768 && x < 1024 && y > 255 && y < 768) left();
  else if (x >= 0  && x < 255  && y > 255 && y < 768) right();
  else                                                  Stop();
}

// --- DHT11 humidity (V2) ---
BLYNK_READ(VPIN_HUMIDITY) {
  DHT.read11(PIN_DHT);
  Blynk.virtualWrite(VPIN_HUMIDITY, DHT.humidity);
}

// --- DHT11 temperature (V3) ---
BLYNK_READ(VPIN_TEMP) {
  Blynk.virtualWrite(VPIN_TEMP, DHT.temperature);
}

// --- Setup ---
void setup() {
  Serial.begin(115200);

  pinMode(PIN_IN1,  OUTPUT);
  pinMode(PIN_IN2,  OUTPUT);
  pinMode(PIN_IN3,  OUTPUT);
  pinMode(PIN_IN4,  OUTPUT);
  pinMode(PIN_WATER, OUTPUT);

  digitalWrite(PIN_WATER, HIGH); // turn water pump on at boot

  Blynk.begin(BLYNK_AUTH_TOKEN, WIFI_SSID, WIFI_PASS);
}

// --- Loop ---
void loop() {
  Blynk.run();
}
