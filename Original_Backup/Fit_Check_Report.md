# Smart Trash Bin Mini Rev G — Fit Check Report

All four printed parts were checked against each other and against the purchased parts (SG90 servo with a worst-case 32 mm horn, Arduino Nano V3, HC-SR04 with its jumper plugs). Checks cover the assembled positions, the full 0–80° lid swing, and every assembly path. Values are in mm unless marked mm³ (overlap volume).

## Fixes made during this check

| Problem found | Fix |
|---|---|
| The Nano's USB connector hit the front-left hatch ledge while dropping into its cradle (8 mm³) | Front hatch ledges moved to y −49.6…−46.0, clear of the USB path |
| The Nano PCB edge grazed the left hatch ledges by 0.05 mm on the way down | Hatch ledges narrowed from 3.0 to 2.5 mm: 0.45 mm clearance |
| Servo snap catch sat only 0.1 mm under the servo tab: too tight for print tolerance | Catch lowered: 0.3 mm gap (servo can rise 0.63 mm before the barrel stops it, so it still snaps) |
| Assembly guide fitted the sensor before the Nano, but the Nano can only drop in while the band is empty | Guide order corrected: Nano first, then sensor |

## Results

| Interface | Check | Value | Result |
|---|---|---|---|
| Bucket-Head | overlap volume (mm3) | 0.0 | OK |
| Bucket-Head | right lip to rim slot walls (mm) | 0.3 | OK |
| Bucket-Head | left lip to rim slot walls (mm) | 0.3 | OK |
| Lid-Head | hinge seam / disc / pin clearance, lid lifted off its rest (mm) | 0.08 | OK* |
| Lid-Head | lid resting on deck (overlap mm3) | 0.0 | OK |
| Lid-Hatch | lid resting on hatch (overlap mm3) | 0.0 | OK |
| Hatch-Head | hatch in band opening (mm) | 0.2 | OK |
| Hatch-Head | hatch overlap (mm3) | 0.0 | OK |
| Horn-Lid | horn in pocket, overlap (mm3) | 0.0 | OK |
| Horn-Head | horn to head (mm) | 0.35 | OK |
| Servo-Head | servo body/tabs to barrel, walls & catch (mm) | 0.3 | OK |
| Nano-Head | Nano overlap (mm3) | 0.0 | OK |
| Sensor-Head | HC-SR04 overlap (mm3) | 0.0 | OK |
| Sensor-Head | transducer can in window, radial (mm) | 0.2 | OK |
| Sensor-Hatch | hatch posts to sensor PCB (mm) | 0.1 | OK |
| Wiring | sensor jumpers to Nano (mm) | 0.5 | OK |
| Wiring | Nano jumpers to sensor (mm) | 3.0 | OK |
| Pivot | pin Ø4.8 in disc hole Ø5.4, radial (mm) | 0.3 | OK |
| Pivot | pin engagement in left disc (mm) | 2.2 | OK |
| Logo | navy inlay inside deboss (%) | 99.999 | OK |
| Logo | navy inlay vs bucket overlap (mm3, <0.05 = mesh rounding) | 0.004 | OK |
| Logo | gold inlay inside deboss (%) | 99.994 | OK |
| Logo | gold inlay vs bucket overlap (mm3, <0.05 = mesh rounding) | 0.007 | OK |
| Logo | black inlay inside deboss (%) | 99.986 | OK |
| Logo | black inlay vs bucket overlap (mm3, <0.05 = mesh rounding) | 0.013 | OK |
| Lid motion 0-80° | min horn-head (mm) | 0.35 | OK |
| Lid motion 0-80° | min lid-sensor (mm) | 2.4 | OK |
| Lid motion 0-80° | min lid-head (mm) | 0.3 | OK |
| Lid motion 0-80° | min lid-hatch (mm) | 2.925 | OK |
| Path | head lowered onto bucket (max overlap mm3) | 0.0 | OK |
| Path | Nano dropped into cradle, band empty (mm3) | 0.0 | OK |
| Path | HC-SR04 lowered (y+2.3) with Nano in place (mm3) | 0.0 | OK |
| Path | HC-SR04 pushed into windows (mm3) | 0.0 | OK |
| Path | hatch dropped in, sensor + Nano in place (mm3) | 0.0 | OK |
| Path | servo clipped in from below, max overlap (mm3) = snap catch only | 2.064 | OK |
| Path | lid fitting: disc spread needed per side (mm) | 2.2 | OK |
| STL | 01_bucket.stl watertight & volume matches CAD (%) | 99.996 | OK |
| STL | 02_head.stl watertight & volume matches CAD (%) | 100.0 | OK |
| STL | 03_lid.stl watertight & volume matches CAD (%) | 99.996 | OK |
| STL | 04_hatch.stl watertight & volume matches CAD (%) | 99.997 | OK |

\* The lid near the hinge is only 0.08 mm above the deck at 0.5° open. That is the lid lifting off its rest, not a clash. The 2.5–80° sweep gives a minimum clearance of 0.3 mm (the pivot pin's running fit).

## Clearance design rules used

| Fit type | Clearance | Where |
|---|---|---|
| Resting contact (by design) | 0 | lid on deck and hatch, head on bucket rim, Nano on cradle ledges |
| Locating / sliding | 0.2–0.3 | bucket lips in rim slots, hatch in band, sensor cans in windows, servo in barrel |
| Running (moving) | 0.3–0.6 | pivot pin 0.3, horn arms 0.35, lid seam 0.6 |
| Snap fits (flex by design) | 0.7 interference | servo catch (insertion only) |

## Assembly order (verified)

1. Head onto bucket: the lips drop into the rim slots, 0.3 mm each side.
2. Servo up into the barrel from below. Only the snap catch flexes (0.7 mm).
3. Nano down into the floor cradle, with the band still empty.
4. HC-SR04 lowered about 2.3 mm behind its final position, then pushed forward through the windows.
5. Hatch dropped in. Its posts end 0.1 mm behind the sensor PCB.
6. Lid: spread each disc 2.2 mm, fit it over the pin and the horn, then drive the horn screw.

Printer tip: print a test of the head's hinge corner first if your printer runs tight; holes typically print 0.1–0.2 mm undersize on FDM.