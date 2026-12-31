# Bluetooth-Controlled Smart Robotic Car

## Project Overview

A team project that uses an Arduino to control a two-motor robotic car and monitor electrical and motion data. The system combines manual movement control, speed adjustment, Bluetooth communication, and sensor monitoring.

## Features

- Manual movement control: Forward, Backward, Left, Right, and Stop.
- Nine selectable speed levels (0–9).
- LED indication based on the selected speed.
- Voltage and current monitoring using the INA219 sensor.
- Motion sensing using the MPU6050.
- Bluetooth communication using the HC-05 module.
- USB Serial communication for testing.

## Hardware Components

- Arduino board
- Two DC motors
- Motor driver
- HC-05 Bluetooth module
- INA219 voltage and current sensor
- MPU6050 accelerometer and gyroscope
- Red, Blue, and Green LEDs
- Battery and robot chassis

## Pin Connections

### Motor Driver

| Arduino Pin | Function |
|---|---|
| 2 | Motor A Direction 1 |
| 3 | Motor A Direction 2 |
| 9 | Motor A PWM |
| 4 | Motor B Direction 1 |
| 7 | Motor B Direction 2 |
| 10 | Motor B PWM |

### LEDs

| Arduino Pin | LED |
|---|---|
| 13 | Red |
| 12 | Blue |
| 8 | Green |

### HC-05 Bluetooth Module

| HC-05 | Arduino |
|---|---|
| TXD | Pin 5 |
| RXD | Pin 6 (through voltage divider) |
| GND | GND |
| VCC | Appropriate power supply |

Bluetooth baud rate: 9600.

### I2C Sensors

The INA219 and MPU6050 communicate with the Arduino through I2C using the Wire library.

For Arduino Uno/Nano:
- SDA: A4
- SCL: A5

## Software Requirements

- Arduino IDE
- Adafruit INA219 Library
- Adafruit MPU6050 Library
- Adafruit Unified Sensor Library
- Wire Library
- SoftwareSerial Library

## Control Commands

| Command | Action |
|---|---|
| F | Move Forward |
| B | Move Backward |
| L | Turn Left |
| R | Turn Right |
| S | Stop |
| 0–9 | Adjust Speed Level |

Commands can be sent through the USB Serial Monitor or a Bluetooth terminal application.

## Bluetooth Sensor Data

The Arduino sends sensor readings through Bluetooth using the following format:

`speedLevel||voltage||current||(pitch,roll)`

- speedLevel: Selected speed level.
- voltage: Voltage reading from INA219.
- current: Current reading from INA219.
- pitch and roll: Motion-angle fields from the MPU6050.

## How to Run

1. Connect the Arduino to your computer.
2. Open `ManualContro_AND_Sensors_Bluetooth.ino` using Arduino IDE.
3. Install the required libraries.
4. Select the correct Arduino board and COM port.
5. Verify and upload the code.
6. Connect to the HC-05 Bluetooth module.
7. Send movement or speed commands.
