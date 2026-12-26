# Arduino UNO Based Smart Parking System

A prototype smart parking system using an Arduino UNO. The system monitors parking-slot occupancy, indicates slot status using LEDs, displays the number of free slots on a 16x2 I2C LCD, and controls an entry/exit barrier using a servo motor.

## Features

- Detects vehicle presence in three parking slots using IR sensors.
- Shows available parking spaces on a 16x2 I2C LCD.
- Uses green LEDs for available slots and red LEDs for occupied slots.
- Opens the entry barrier when at least one slot is available.
- Opens the exit barrier when a vehicle is detected at the exit.

## Components (assumed wiring)

- Arduino UNO
- 5 IR obstacle sensor modules (3 slot sensors, 1 entry sensor, 1 exit sensor)
- SG90 or compatible servo motor
- 16x2 LCD with I2C backpack
- 3 green LEDs and 3 red LEDs
- 6 current-limiting resistors (typically 220 ohm)
- Breadboard, jumper wires and suitable regulated power supply

**Important:** This is a starter implementation based on the functionality discussed. Check the actual components and wiring in your prototype before powering it. Do not power a servo from the Arduino 5V pin if it causes resets; use a suitable regulated 5V supply and connect grounds together.

## Pin connections

| Module | Arduino UNO pin |
|---|---|
| Slot IR sensors 1, 2, 3 OUT | D2, D3, D4 |
| Entry IR sensor OUT | D5 |
| Exit IR sensor OUT | D6 |
| Green LEDs for slots 1, 2, 3 | D7, D8, D9 |
| Red LEDs for slots 1, 2, 3 | D10, D11, D12 |
| Servo signal | A0 |
| I2C LCD SDA | A4 |
| I2C LCD SCL | A5 |
| Sensor/LCD VCC and GND | As required by module |

LEDs must be connected with a series resistor. Confirm the LCD I2C address; the sketch uses `0x27` (some modules use `0x3F`).

## Software

1. Install the Arduino IDE.
2. Install the `LiquidCrystal_I2C` library using Library Manager.
3. The `Servo` library is included with the Arduino IDE.
4. Open `Code/Smart_Parking.ino`.
5. Select **Arduino UNO** and the correct COM port.
6. Verify the pin connections, then upload.

## Sensor logic

The sketch assumes common IR obstacle modules that output **LOW when an object is detected**. If your modules output HIGH on detection, change `sensorDetected()` in the sketch.

## Limitations and future improvements

- Add sensor filtering/debouncing for noisy environments.
- Add a proper vehicle-passing sensor arrangement so the gate closes only after the vehicle fully passes.
- Add Wi-Fi/Bluetooth monitoring and a mobile/web dashboard.
- Design a PCB after testing the breadboard circuit.

## Repository structure

```text
Arduino-Smart-Parking-System/
├── Code/
│   └── Smart_Parking.ino
├── Images/
└── README.md
```

## Author
## Author

**Name:** Pratik Jamdhade  
**Department:** Electronics and Telecommunication Engineering (ENTC)  
**College:** Pravara Rural Engineering College  
**Project:** Arduino UNO Based Smart Parking System  

**Skills Used:**
- Arduino Programming
- Embedded Systems
- Electronics and Circuit Design
- Sensor Interfacing
- Microcontroller Programming

**GitHub:** https://github.com/pratikjamdhadeet25-afk


