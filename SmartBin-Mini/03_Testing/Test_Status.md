# Test status

**No physical test has been recorded.** Nothing below has been run. Expected values come from the firmware and design documents.

## Functional tests

| # | Test | Expected | Result |
|---|---|---|---|
| 1 | Compile and upload with `CAL_MODE` 0 | Success, `Smart bin ready.` printed | Not run |
| 2 | Hand at 5 cm to 15 cm | Lid opens, fully open in about 1 s | Not run |
| 3 | Object beyond 15 cm | Lid stays closed | Not run |
| 4 | Remove hand | Lid closes after about 4 s | Not run |
| 5 | Keep hand in place | Lid stays open | Not run |
| 6 | Hand returns during closing | Lid reopens | Not run |
| 7 | Watch the closing movement | Note any jerking | Not run |
| 8 | Leave idle for 30 minutes | No false openings | Not run |
| 9 | Repeat 50 open and close cycles | No missed cycles or resets | Not run |

## Electrical checks

| # | Check | Expected | Result |
|---|---|---|---|
| 10 | Voltage at the 5V pin while idle and while the servo moves | No large drop | Not run |
| 11 | Nano behaviour at servo start-up | No reset | Not run |
| 12 | Capacitor polarity before first power-up | + on 5 V | Not run |
| 13 | Remove power with the lid fully open | Record whether it closes | Not run |

For each run, record the date, who tested, the hardware used and the measured result.
