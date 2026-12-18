# Smart Automatic Trash Bin Mini

An Arduino Nano project that opens a small trash bin lid when a nearby object, such as a hand, is detected, closes it automatically, and lights a red LED when the bin is full.

![Design render of the bin with the lid closed](07_Assets/01_closed_view.png)

*Design render, not a photograph of the built unit.*

More renders: [lid open](07_Assets/02_open_view.png) · [internal view](07_Assets/03_internal_view.png) · [cutaway](07_Assets/04_cutaway_view.png) · [annotated system](07_Assets/05_annotated_system.png) · [operating states](07_Assets/06_operating_states.png). Internal views are conceptual illustrations.

## Academic information

| Item | Details |
|---|---|
| University | Minia National University |
| Faculty | Faculty of Computers and Artificial Intelligence |
| Department | Artificial Intelligence |
| Course | Selected Topics in AI |
| Subject area | Embedded Systems |
| Academic year | 2026–2027 |
| Course instructor | Dr. Enas Elgeldawi |
| Teaching assistant | Salman Mohamed |

## Team members

1. Mohamed Emad Fayez
2. Moaz Ahmed Mohamed
3. Arzaq Ghoneim Mohamed
4. Ahmed Reda Mohamed
5. Khaled Hussein Yousef
6. Mohamed Abdel Rahim Mahrous
7. Retag Ashraf Farouk
8. Rawan Hashem Abdel Fattah
9. Tassneem Bahaa Hassan
10. Hanan Rafik Mohamed

## Deliverables

| Deliverable | Files |
|---|---|
| Project documentation (English) | [PDF](04_Documentation/SmartBin_Project_Documentation.pdf) · [DOCX](04_Documentation/SmartBin_Project_Documentation.docx) |
| Presentation (English) | [PDF](05_Presentation/SmartBin_Presentation.pdf) · [PPTX](05_Presentation/SmartBin_Presentation.pptx) |
| Study guide (Arabic) | [PDF](06_Study_Guide/SmartBin_Arabic_Study_Guide.pdf) · [DOCX](06_Study_Guide/SmartBin_Arabic_Study_Guide.docx) |

## Hardware components

| Component | Role |
|---|---|
| Arduino Nano V3 (ATmega328P) | Controller |
| HC-SR04 ultrasonic sensor (external) | Hand detection; upper front face |
| HC-SR04 ultrasonic sensor (internal) | Fill detection; upper rear inner wall |
| Red LED with 220 Ω series resistor | Bin-full indication; left side |
| SG90 micro servo (180°) | Lid actuator |
| 470 µF / 16 V electrolytic capacitor | Buffer on the servo supply |
| USB 5 V supply and data cable | Power and programming |
| Jumper wires | Connections |

| Signal | Arduino pin |
|---|---|
| External HC-SR04 TRIG / ECHO | D7 / D6 |
| Internal HC-SR04 TRIG / ECHO | D4 / D3 |
| Servo signal | D9 |
| Red LED (through 220 Ω) | D10 |

Details: [hardware notes](02_Hardware/Hardware_Notes.md) and [reference wiring diagram](02_Hardware/SmartBin_Wiring_Diagram.png).

## Implemented functionality

- Distance measurement as the median of 5 ultrasonic readings, for both sensors
- Hand window: 2.0 < distance < 15.0 cm, two consecutive detections
- Four-state machine: `CLOSED`, `OPENING`, `OPEN`, `CLOSING`
- Time-based servo movement (commanded 180° closed, 0° open) and a 4 s hold timer using `millis()`
- Reopening when a nearby object is detected during closing
- Servo detached while the lid is closed
- Fill check every 3 s while the lid is closed, after a 1.5 s settling delay
- Full below 6 cm, cleared above 9 cm (hysteresis), each confirmed by three consecutive checks
- Red LED on when full, with a self-test flash at start-up. A full bin does not stop the lid
- Serial messages and calibration mode at 115200 baud

The result is full or not full only; there is no percentage, volume measurement or buzzer.

The project does **not** implement artificial intelligence, machine learning, Hill Climbing or any other optimization algorithm.

Algorithms and calibration: [technical reference](04_Documentation/Technical_Reference.md).

## Firmware setup

Sketch: [01_Firmware/smart_bin_fill/smart_bin_fill.ino](01_Firmware/smart_bin_fill/smart_bin_fill.ino)

1. Open `smart_bin_fill.ino` in the Arduino IDE. Keep it inside the `smart_bin_fill` folder.
2. Select board **Arduino Nano**, processor **ATmega328P**. If the upload fails, try **ATmega328P (Old Bootloader)**.
3. Install the CH340 driver if the serial port does not appear.
4. The sketch uses the `Servo` library. Install it from the Library Manager if the IDE reports it missing.
5. Check that `CAL_MODE` is `0` for normal operation, then upload.
6. Optional: open the Serial Monitor at 115200 baud to see `open`, `close`, `fill dist` and `bin FULL` / `bin ok` messages.

Compilation was not verified during project preparation.

## Project structure

```
SmartBin-Mini/
├── 01_Firmware/smart_bin_fill/  Arduino sketch
├── 02_Hardware/                 Wiring diagram and hardware notes
├── 03_Testing/                  Test status and checklist
├── 04_Documentation/            Project report and technical reference
├── 05_Presentation/             Presentation
├── 06_Study_Guide/              Arabic study guide
├── 07_Assets/                   Design renders and university logo
└── README.md
```

## Status and limitations

The project team confirms that the built prototype works. Quantitative performance measurements were not formally recorded, and no independent test was run while updating these documents.

- **The sketch commands a 180° sweep, while the original enclosure design describes 80° of lid travel.** The physical angle has not been measured. A servo held against a stop draws high current.
- **The reference wiring diagram alone is not enough to rebuild the circuit:** the Nano has one 5V pin, and the distribution used in the built unit is not documented. See the [electrical concerns](02_Hardware/Hardware_Notes.md#open-electrical-concerns).
- Fill detection sees only the nearest surface in front of the internal sensor. Uneven or soft waste can be missed, and a missing echo counts as not full.
- The full state is not kept after power loss.
- Sequential reading reduces, but does not eliminate, interference between the sensors.
- The closing movement advances in steps of at least 3°, so it may look jerky.
- The external sensor faces forward and may not see a hand above the open bin.
- The lid may stay open if power is lost while it is fully open.
- Calibration input is not fully validated and can drive the servo too far.
