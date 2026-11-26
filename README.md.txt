# ESP32 RFID Access Control System

An RFID-based access control project using ESP32 and RC522 RFID reader.

## Project Features
- Authorized RFID Keychain – Access Granted
- Unauthorized RFID Card – Access Denied
- Unknown RFID – Access Denied
- 16x2 I2C LCD status display
- Green LED for authorized access
- Red LED for denied access
- Passive buzzer alert

## Components Required
- ESP32 Dev Board
- RC522 RFID Reader
- 16x2 I2C LCD
- RFID Card
- RFID Keychain
- Red LED
- Green LED
- Passive Buzzer
- 220Ω Resistors
- Jumper Wires

## Pin Connections

### RC522 to ESP32

| RC522 | ESP32 |
|---|---|
| SDA | GPIO 5 |
| SCK | GPIO 18 |
| MOSI | GPIO 23 |
| MISO | GPIO 19 |
| RST | GPIO 4 |
| 3.3V | 3V3 |
| GND | GND |

### LCD to ESP32

| LCD | ESP32 |
|---|---|
| SDA | GPIO 21 |
| SCL | GPIO 22 |
| VCC | 5V (if supported) |
| GND | GND |

### Other Components

| Component | ESP32 |
|---|---|
| Green LED | GPIO 25 |
| Red LED | GPIO 26 |
| Buzzer | GPIO 27 |

## Software Required
- Arduino IDE 2
- MFRC522 Library
- LiquidCrystal_I2C Library

## Working Principle

The RC522 RFID reader scans the RFID tag and sends its UID to the ESP32.

The ESP32 checks the UID:
- Authorized keychain: Green LED ON and Access Granted.
- Unauthorized card: Red LED ON and Access Denied.
- Unknown RFID: Access Denied.

## Project Code

The complete Arduino source code is available in this repository.

## Author
MaxturboDIY

Instagram: instagram.com/maxturbo_diy

Youtube: youtube.com/@MaxturboDIY