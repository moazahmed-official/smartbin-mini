# Smart Automatic Trash Bin Mini

An Arduino Nano project that opens a small trash bin lid when a hand is detected, then closes it automatically.

Course: Selected Topics in AI (embedded systems project)

> **Status:** the project has been built and works, as confirmed by the project owner. The firmware is the final approved baseline. No test log or measurements are recorded, and the physical wiring arrangement has not been documented. Read [Current limitations](#current-limitations) before rebuilding the circuit.

## Problem

Opening a trash bin by hand means touching a surface that is often dirty. This project removes that contact by sensing a nearby hand and moving the lid with a servo.

## Objectives

- Detect a hand in front of the bin with an ultrasonic sensor.
- Open and close the lid automatically with a servo motor.
- Reject single false sensor readings.
- Keep the lid open while the hand is still there, and reopen it if a hand returns during closing.
- Stop driving the servo while the lid is closed.

## Hardware components

| Component | Role |
|---|---|
| Arduino Nano V3 (ATmega328P) | Controller |
| HC-SR04 ultrasonic sensor | Hand detection |
| SG90 micro servo (180°) | Lid actuator |
| 470 µF / 16 V electrolytic capacitor | Buffer on the servo supply |
| USB 5 V supply and data cable | Power and programming |
| Jumper wires | Connections |

| Signal | Arduino pin |
|---|---|
| HC-SR04 TRIG | D5 |
| HC-SR04 ECHO | D6 |
| Servo signal | D9 |

Details: [hardware notes](02_Hardware/Hardware_Notes.md) and [wiring diagram](02_Hardware/SmartBin_Wiring_Diagram.png).

## Implemented features

These are present in the firmware. The owner confirms that the project works; individual features have no recorded test results.

- Distance measurement as the median of 5 ultrasonic readings
- Detection window between 2 cm and 15 cm
- Two consecutive detections required
- Four-state machine: `CLOSED`, `OPENING`, `OPEN`, `CLOSING`
- Time-based servo sweep and 4 s hold timer using `millis()`
- Reopening when a hand appears during closing
- Servo detached while the lid is closed
- Calibration mode over serial at 115200 baud

The project does **not** implement artificial intelligence, machine learning, Hill Climbing or any other optimization algorithm.

## System operation

1. At power-up the servo moves to the closed angle, then detaches.
2. A hand is detected within 15 cm on two consecutive measurements.
3. The lid opens through 80°.
4. It stays open for 4 s. The timer restarts while the hand is still detected.
5. The lid closes. If a hand appears, it opens again.
6. The servo detaches and waits for the next hand.

Algorithms and calibration: [technical reference](04_Documentation/Technical_Reference.md).

## Firmware

[01_Firmware/SmartBin_Nano/SmartBin_Nano.ino](01_Firmware/SmartBin_Nano/SmartBin_Nano.ino)

## Arduino IDE setup

1. Open `SmartBin_Nano.ino`. Keep it inside the `SmartBin_Nano` folder.
2. Select board **Arduino Nano**, processor **ATmega328P**. If the upload fails, try **ATmega328P (Old Bootloader)**.
3. Install the CH340 driver if the serial port does not appear.
4. The sketch uses the `Servo` library. Install it from the Library Manager if the IDE reports it missing.
5. Check that `CAL_MODE` is `0` for normal operation, then upload.
6. Optional: open the Serial Monitor at 115200 baud to see `open` and `close` messages.

Compilation has not been verified during project preparation.

Full report: [project documentation (PDF)](04_Documentation/SmartBin_Project_Documentation.pdf).

## Project structure

```
SmartBin-Mini/
├── 01_Firmware/SmartBin_Nano/   Arduino sketch
├── 02_Hardware/                 Wiring diagram and hardware notes
├── 03_Testing/                  Test status and checklist
├── 04_Documentation/            Technical reference and project report
├── 05_Presentation/             Empty: not started
├── 06_Study_Guide/              Empty: not started
├── 07_Assets/                   Computer renders and university logo
└── README.md
```

The images in `07_Assets` are computer renders, not photographs of a built unit.

## Current limitations

- **The reference wiring diagram alone is not enough to rebuild the circuit:** the Nano has one 5V pin, and the distribution used in the built unit is not documented. See the [electrical concerns](02_Hardware/Hardware_Notes.md#open-electrical-concerns).
- No individual test results or measurements are recorded.
- The closing movement advances in steps of at least 3°, so it may look jerky.
- The sensor faces forward and may not see a hand above the open bin.
- The lid may stay open if power is lost while it is fully open.
- Calibration input is not fully validated and can drive the servo too far.
