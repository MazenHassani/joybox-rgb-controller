# JoyBox - RGB LED Controller

An ESP8266-based RGB LED strip controller with a web interface and Blynk app control.

Pick any color from your phone and the LED strip lights up. Uses a web-based color knob or the Blynk IoT app for control.

**Built:** 2017

## What's in here
- `BOX/` - Main Blynk-based ESP8266 firmware
- `ESP8266_Standalone/` - Standalone ESP8266 sketch (joystick robot + DHT11)
- `Change-RGB-LED-connected-to-ESP12E-from-Web-Page-using-knob-master/` - Web-based color picker with jQuery knob
- `esptool-master/` - ESP flashing tool

---

## ESP8266_Standalone — Blynk Robot Controller

Controls a 4-wheel robot via an L298N motor driver using a Blynk joystick widget. Also reads temperature and humidity from a DHT11 sensor, and keeps a water pump active on boot.

### 1. config.h Setup

Credentials are **not** stored in the sketch. Before flashing:

1. Copy `ESP8266_Standalone/config.h.example` (or create `config.h` from scratch).
2. Fill in your values:

```cpp
#define BLYNK_AUTH_TOKEN  "your-token-here"
#define WIFI_SSID         "YourNetwork"
#define WIFI_PASS         "YourPassword"
```

> `config.h` is listed in `.gitignore` — it will never be committed.

### 2. Blynk App Setup

1. Install **Blynk** (legacy app or Blynk IoT) on your phone.
2. Create a new project for **ESP8266**.
3. Copy the auth token into `config.h`.
4. Add the following widgets:

| Widget | Virtual Pin | Settings |
|--------|-------------|----------|
| Joystick | V1 | Send on release: OFF; x/y range: 0–1023 |
| Value Display (Humidity %) | V2 | Reading frequency: Push |
| Value Display (Temperature °C) | V3 | Reading frequency: Push |

### 3. Wiring

#### L298N Motor Driver → NodeMCU

| L298N Pin | NodeMCU Pin | Notes |
|-----------|-------------|-------|
| IN1 | D4 | Left motor A |
| IN2 | D3 | Left motor B |
| IN3 | D2 | Right motor A |
| IN4 | D1 | Right motor B |
| VCC | Vin / external 7–12 V | Motor supply |
| GND | GND | Common ground |
| 5V out | 3V3 (optional) | Logic supply |

#### DHT11 Sensor → NodeMCU

| DHT11 Pin | NodeMCU Pin |
|-----------|-------------|
| VCC | 3V3 |
| DATA | D5 |
| GND | GND |

#### Water Pump Relay → NodeMCU

| Relay Pin | NodeMCU Pin | Notes |
|-----------|-------------|-------|
| IN | D6 | HIGH = pump on |
| VCC | Vin / external | Relay coil supply |
| GND | GND | |

### 4. Joystick Zones

The Blynk joystick reports x/y in 0–1023 range (centre ≈ 512):

| Direction | x range | y range |
|-----------|---------|---------|
| Forward   | 255–768 | 0–255   |
| Backward  | 255–768 | 768–1024 |
| Left      | 768–1024 | 255–768 |
| Right     | 0–255   | 255–768 |
| Stop      | (all other positions) | |
