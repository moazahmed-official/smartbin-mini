# Test status

**Owner confirmation:** the physical project, including the fill indicator, works. No independent test was run while updating the documents.

**Recorded evidence:** none. No individual test below has a logged result, so each is marked "Not recorded". Expected values come from the firmware and design documents.

## Functional tests

| # | Test | Expected | Result |
|---|---|---|---|
| 1 | Compile and upload with `CAL_MODE` 0 | Success, `Smart bin ready.` printed | Not recorded |
| 2 | Hand at 5 cm to 15 cm | Lid opens, fully open in about 2.2 s (calculated) | Not recorded |
| 3 | Object beyond 15 cm | Lid stays closed | Not recorded |
| 4 | Remove hand | Lid closes after about 4 s | Not recorded |
| 5 | Keep hand in place | Lid stays open | Not recorded |
| 6 | Hand returns during closing | Lid reopens | Not recorded |
| 7 | Watch the closing movement | Note any jerking | Not recorded |
| 8 | Leave idle for 30 minutes | No false openings | Not recorded |
| 9 | Repeat 50 open and close cycles | No missed cycles or resets | Not recorded |

## Fill indicator tests

| # | Test | Expected | Result |
|---|---|---|---|
| 10 | Power up | LED flashes once | Not recorded |
| 11 | Surface closer than 6 cm to the internal sensor, lid closed | LED on after three checks (about 6 to 9 s) | Not recorded |
| 12 | Surface between 6 cm and 9 cm | LED state unchanged | Not recorded |
| 13 | Surface farther than 9 cm | LED off after three checks | Not recorded |
| 14 | Hand in front while the LED is on | Lid opens normally | Not recorded |
| 15 | Uneven or soft waste | Note missed or false detections | Not recorded |

## Electrical checks

| # | Check | Expected | Result |
|---|---|---|---|
| 16 | Voltage at the 5V pin while idle and while the servo moves | No large drop | Not recorded |
| 17 | Nano behaviour at servo start-up | No reset | Not recorded |
| 18 | Capacitor polarity before first power-up | + on 5 V | Not recorded |
| 19 | Remove power with the lid fully open | Record whether it closes | Not recorded |
| 20 | Lid at both ends of the commanded 180° sweep | No stalling or buzzing | Not recorded |

For each run, record the date, who tested, the hardware used and the measured result.
