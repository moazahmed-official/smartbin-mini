# Technical reference

Working notes taken from `SmartBin_Nano.ino`, to support the later report, presentation and study guide. Timing figures are calculated from the code, not measured.

## System architecture

```
HC-SR04 --ECHO (D6)--> Arduino Nano --PWM (D9)--> SG90 servo --> lid
        <--TRIG (D5)--      |
                       USB: 5 V power and serial
```

Input (sensor) → processing (filtering and state machine) → output (servo).

## Constants

| Name | Value | Meaning |
|---|---|---|
| `CLOSED_ANGLE` | 90 | Set by calibration |
| `OPEN_ANGLE` | 10 | 10 or 170, set by calibration |
| `DETECT_CM` | 15.0 | Detection threshold |
| `MIN_CM` | 2.0 | Readings at or below this are ignored |
| `HOLD_MS` | 4000 | Time the lid stays open |
| `STEP_MS` | 12 | Opening speed, ms per degree |
| `STEP_MS_CL` | 18 | Closing speed, ms per degree |
| `CONFIRM` | 2 | Consecutive detections required |
| `CAL_MODE` | 0 | 1 enables calibration mode |

## Algorithms

### Distance measurement (`readOnceCm`)

A 10 µs pulse on TRIG, then `pulseIn` measures the ECHO pulse with a 25 ms timeout. Distance in cm is the pulse time in µs divided by 58. No echo returns 999.

### Median filter (`readCm`)

Takes 5 readings 8 ms apart, sorts them by insertion sort and returns the middle value. A single spike cannot change the result.

### Confirmation (`handPresent`)

A hand is a distance above 2 cm and below 15 cm. A counter increases on each detection and resets on a miss. Two consecutive detections count as a hand.

### State machine (`loop`)

| State | Event | Next state |
|---|---|---|
| `CLOSED` | Hand detected | `OPENING` |
| `OPENING` | Open angle reached | `OPEN` |
| `OPEN` | Hand detected | stays `OPEN`, timer restarts |
| `OPEN` | 4 s elapsed | `CLOSING` |
| `CLOSING` | Hand detected | `OPENING` |
| `CLOSING` | Closed angle reached | `CLOSED`, servo detached after 300 ms |

The sensor is not polled during `OPENING`.

### Servo control (`stepToward`, `attachServo`)

The number of degrees to move is the elapsed time divided by the time per degree. A full 80° takes about 1.0 s to open and 1.4 s to close. The current angle is written before attaching the servo, to avoid a jump.

### Timing

`millis()` drives the hold timer and the sweep. The code also blocks: `delay(8)` after each reading, `delay(15)` in each loop, `delay(300)` before detaching, `delay(600)` at start-up, and `pulseIn`. The sensor is read by polling; the sketch defines no interrupts.

### Serial communication

115200 baud. Normal mode prints `Smart bin ready.`, `open` and `close`. Calibration mode reads an angle.

## Calibration

This is the procedure documented with the project. No record of its execution is available.

1. With the servo horn not yet fitted to the lid, set `CAL_MODE` to 1, upload, and open the Serial Monitor at 115200 baud with the "Newline" line ending.
2. The servo moves to 90°, the closed position. Fit the horn and lid in the closed position.
3. Type `10` and press Enter. The lid should open about 80°. If it pushes downward instead, use `170`.
4. Put that value in `OPEN_ANGLE` and fine-tune `CLOSED_ANGLE` until the lid rests without buzzing.
5. Set `CAL_MODE` to 0 and upload again.

Cautions:

- A wrong direction pushes the lid against its stop and can stall the servo. Be ready to unplug USB.
- Non-numeric input is read as 0 and moves the servo to 0°. Type numbers only.
- If `CLOSED_ANGLE` changes, change `OPEN_ANGLE` by the same amount to keep 80° of travel.

## Known firmware issues

Line numbers refer to the current sketch. The sketch is the approved baseline and is not changed; these notes are observations from reading it.

| Lines | Issue |
|---|---|
| 107, 121, 126 | The sensor is polled during `CLOSING`, so each loop takes at least 55 ms and the servo moves at least 3° per step, more when no echo returns. |
| 98–102 | Calibration accepts any value from 0 to 180, and non-numeric input becomes 0. |
| 11, 21 | Broken and duplicated comment text. |
| 88 | The calibration message says "horn horizontal", which does not match the current horn position. |
| 48–50, 58–60, 67 | Several statements per line reduce readability. |

Possible concern: readings are only 8 ms apart, shorter than the 60 ms cycle usually advised for the HC-SR04, so late echoes could cause false readings.
