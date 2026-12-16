# Smart Trash Bin Mini — Rev G "Monolith Nano"

Rev F's simple Monolith body, back on the **Arduino Nano V3** (Type-C or mini-USB).

| | Rev F (ESP32) | Rev G (Nano) |
|---|---|---|
| Printed parts | 4 | 4 (bucket, head, lid, hatch) |
| Screws / inserts | 1 / 0 | 1 / 0 (servo horn screw only) |
| Soldering | ECHO divider | **none** (5 V logic, all dupont) |
| Front band depth | 30 mm | **22 mm** |
| Chute (opening) | 60 × 48 | **60 × 56** |
| Outside size | 72.3 × 105 × 128.5 | same |

What changed from Rev F:
- The ESP32 cradle became a Nano cradle (pocket 44.0 × 19.3, 4 corner ledges 4.5 mm high, 4 L-stops). The Nano sits upside-down with its header rows on either side of the sensor wires.
- The front band is 8 mm shorter, so the trash opening grows by 8 mm.
- The USB window is 14 × 10.4 and fits Type-C or mini-USB plugs (both plug paths checked).
- Firmware uses the Rev C Nano code with Rev G calibration notes. Pins: TRIG D5, ECHO D6, servo D9.

MNU logo (new): the bucket's front face carries the Minia National University logo, Ø50 mm, debossed 0.6 mm (wall stays 1.4 mm). Print it single-colour (paint-fill optional), or on a multi-colour printer add `STL/01_bucket_logo_inlay_navy/_gold/_black.stl` — they are already positioned in the bucket's coordinates, so import them with the bucket as one object and assign colours.

Horn fit (updated): the lid's right disc has a universal pocket — two 6.2 mm slots at 45°, 2.2 deep, open at the rim — so any SG90 horn up to 32.1 mm span fits (4 equal arms, 4 unequal arms, 2 arms or single arm). The arm tips run in a hidden Ø33.8 groove inside the head; the outer side face is unchanged. No horn trimming needed.

Fit check (fitcheck_g.py, see docs/Fit_Check_Report.md): 40 checks covering every interface, the lid swing and all assembly paths. Fixed during the check: hatch ledges moved and narrowed so the Nano drops in freely; servo catch gap opened to 0.3 mm; guide order corrected (Nano before sensor).

Verification (cg.py): no interference 0–80° in 2.5° steps (lid seam 0.6 mm, 32 mm worst-case horn 0.35 mm, pivot pin 0.3 mm running fit). The servo insertion path is clear apart from the 0.7 mm snap catch, and all STLs are watertight. Lid torque is 0.096 kg·cm (SG90 margin ×19). No part needs supports.

| Folder | Contents |
|---|---|
| STEP/ | 4 parts + closed / open-80° assemblies |
| STL/ | 4 print-ready parts, pre-oriented + 3 optional logo colour inlays |
| drawings/ | Engineering drawings (5 sheets) + Nano wiring diagram |
| docs/ | Assembly guide PDF, BOM with Egyptian links, Fit_Check_Report.md (40 checks) |
| firmware/ | SmartBin_Nano.ino |
| renders/ | Closed, open, rear hinge, exploded, cutaway, front logo |
| source/ | CadQuery model, checks, exporters, drawing/guide/wiring generators |
