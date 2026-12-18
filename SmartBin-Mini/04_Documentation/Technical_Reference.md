# Technical reference

Working notes taken from `smart_bin_fill.ino`. Timing figures are calculated from the code, not measured.

## System architecture

```
External HC-SR04 --ECHO (D6), TRIG (D7)--+
                                         +--> Arduino Nano --D9--> SG90 servo --> lid
Internal HC-SR04 --ECHO (D3), TRIG (D4)--+          |      --D10-> 220 ohm --> red LED
                                             USB: 5 V power and serial
```

## Constants

| Name | Value | Meaning |
|---|---|---|
| `CLOSED_ANGLE` | 180 | Commanded servo angle, lid closed |
| `OPEN_ANGLE` | 0 | Commanded servo angle, lid open |
| `DETECT_CM` | 15.0 | Hand threshold |
| `MIN_CM` | 2.0 | Readings at or below this are ignored |
| `HOLD_MS` | 4000 | Time the lid stays open after the last detection |
| `STEP_MS` | 12 | Opening speed, ms per degree |
| `STEP_MS_CL` | 18 | Closing speed, ms per degree |
| `CONFIRM` | 2 | Consecutive hand detections required |
| `FULL_CM` | 6.0 | Full when strictly closer than this |
| `FULL_HYST_CM` | 3.0 | Cleared when strictly farther than 9.0 cm |
| `FILL_EVERY_MS` | 3000 | Scheduled interval between fill checks |
| `FILL_SETTLE_MS` | 1500 | Wait after the lid closes |
| `FILL_CONFIRM` | 3 | Consecutive checks needed to change state |
| `CAL_MODE` | 0 | 1 enables calibration mode |
| `FILL_DEBUG` | 1 | Prints every fill distance |

## Algorithms

### Distance measurement (`readOnceCm`)

A 10 µs pulse on TRIG, then `pulseIn` measures ECHO with a 25 ms timeout. Distance in cm is the time in µs divided by 58. No echo returns 999.

### Median filter (`readCm`)

Takes up to 5 readings, sorts them by insertion sort and returns the middle value. The gap between readings is 8 ms for the hand and 30 ms for the fill check.

### Hand confirmation (`handPresent`)

A hand is a distance above 2 cm and below 15 cm. A counter increases on each detection (capped at 10) and resets on a miss. Two count as a hand.

### Fill detection (`checkFill`)

Runs only when the state is `CLOSED`, no hand is confirmed, more than 1500 ms have passed since closing and at least 3000 ms since the last check. A reading counts against the present state if it is below 6 cm (not full) or above 9 cm (full). Three in a row flip the state and the LED; any other reading resets the count.

Notes: the count is not reset when the lid opens; no echo (999) counts towards "not full"; the state is not stored across power loss.

### State machine (`loop`)

| State | Event | Next state |
|---|---|---|
| `CLOSED` | Hand confirmed | `OPENING` |
| `CLOSED` | Fill check due | `CLOSED` |
| `OPENING` | Open angle reached | `OPEN` |
| `OPEN` | Hand confirmed | stays `OPEN`, timer restarts |
| `OPEN` | More than 4 s | `CLOSING` |
| `CLOSING` | Hand confirmed | `OPENING` |
| `CLOSING` | Closed angle reached | `CLOSED`, servo detached after 300 ms |

The external sensor is not polled during `OPENING`.

### Servo control (`stepToward`, `attachServo`)

Degrees to move = elapsed time / time per degree. The 180° sweep takes about 2.2 s to open and 3.2 s to close (nominal). Pulses: 180° = 2400 µs, 0° = 544 µs. The current angle is written before attaching.

### Timing

| Quantity | Value | Kind |
|---|---|---|
| Fill interval / settling delay | 3000 ms / 1500 ms | scheduled constants |
| One fill check at 10 cm / with no echo | about 153 ms / 275 ms | calculated |
| One hand measurement | about 40 to 165 ms | calculated |
| Full-state change | about 6 to 9 s | estimated from the schedule |

The code blocks in `pulseIn` and `delay()`, so scheduled intervals are minimums. The hand sensor is not read during a fill check.

### Serial communication

115200 baud. Normal mode prints `Smart bin ready.`, `open`, `close`, `fill dist = … cm`, `bin FULL` and `bin ok`.

## Calibration (not needed for normal operation)

1. Set `CAL_MODE` to 1, upload, and open the Serial Monitor at 115200 baud with "Newline".
2. The servo moves to 90°. Type an angle from 0 to 180 and press Enter. The angle and both sensor distances are printed.
3. The finished build uses `CLOSED_ANGLE` = 180 and `OPEN_ANGLE` = 0.
4. Set `CAL_MODE` back to 0 and upload again.

Cautions: a wrong angle can push the lid against a stop and stall the servo, so be ready to unplug USB. Non-numeric input is read as 0 and moves the servo.

## Observations on the firmware

The only functional change to the supplied sketch is the pair of angle values. These notes are from reading it.

| Lines | Observation |
|---|---|
| 49–50 | The 180° commanded sweep is larger than the 80° lid travel in the enclosure design. |
| 141 | The calibration message says "horn horizontal", left over from an earlier setup. |
| 154–157 | Calibration accepts 0 to 180 without further checks; non-numeric input becomes 0. |
| 163, 179–181 | The sensor is polled during `CLOSING`, so the servo moves at least 3° per step. |
| 167–169 | A fill check blocks hand detection while it runs. |
