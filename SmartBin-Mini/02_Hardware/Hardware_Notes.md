# Hardware notes

Sources: the firmware, the wiring diagram, the bill of materials and the assembly guide. **The project owner confirms that the built project works.** The exact physical wiring and power distribution have not been independently checked, so these notes describe the design and are not proof that it is safe to copy.

## Components

### Arduino Nano V3 (ATmega328P)

- 8-bit AVR microcontroller, 16 MHz clock, 5 V logic
- Documented part: Nano ATmega328PU-TH with CH340G USB converter, USB Type-C. A mini-USB Nano is listed as an alternative.
- Header pins must already be soldered.

### HC-SR04 ultrasonic sensors (2)

- 4 pins: VCC, TRIG, ECHO, GND
- Powered from 5 V, so ECHO connects directly to the 5 V Nano without a divider
- Nominal range 2 cm to 400 cm
- **External sensor:** mounted horizontally on the upper front face, facing outward; detects a hand (2 cm to 15 cm)
- **Internal sensor:** mounted near the upper rear inner wall of the waste compartment, facing the waste (not under the lid); full below 6 cm, cleared above 9 cm. Its exact mounting angle is not confirmed.

### Red LED

- Mounted on the left side of the enclosure, slightly below the front sensor
- D10 → 220 Ω → anode; cathode → GND. About 13.6 mA if the LED drops 2 V (assumed, not measured)
- On/off only; it flashes for 300 ms at start-up

### SG90 micro servo

- 180° positional servo. The continuous-rotation (360°) version is not suitable.
- Leads: orange = signal, red = 5 V, brown = ground
- Rated torque used in the design: 1.8 kg·cm
- Calculated peak lid load: 0.096 kg·cm (theoretical; friction not included)

### Capacitor

- 470 µF, 16 V electrolytic, 10 × 18 mm
- Connected across the servo supply: **+ to 5 V, − to ground**. Reversing it can destroy it.
- Place it close to the servo connector.

### Power supply

- USB 5 V into the Nano USB port. No battery or power switch.
- The wiring diagram asks for an adapter of at least 1 A or a power bank.
- In the reference design, the servo and both sensors are powered from the Nano 5V pin.

## Connections

| From | To |
|---|---|
| External HC-SR04 VCC / GND | Nano 5V / GND |
| External HC-SR04 TRIG | Nano D7 |
| External HC-SR04 ECHO | Nano D6 |
| Internal HC-SR04 VCC / GND | Nano 5V / GND |
| Internal HC-SR04 TRIG | Nano D4 |
| Internal HC-SR04 ECHO | Nano D3 |
| Servo signal (orange) | Nano D9 |
| Servo V+ (red) | Nano 5V |
| Servo GND (brown) | Nano GND |
| 220 Ω resistor | Nano D10 to LED anode |
| LED cathode | Nano GND |
| Capacitor + | Servo 5 V |
| Capacitor − | Servo ground |

All grounds are common. The diagram is in [PNG](SmartBin_Wiring_Diagram.png) and [PDF](SmartBin_Wiring_Diagram.pdf). It is a connection diagram, not a schematic, and its pin positions are not the physical Nano layout.

## Bill of materials

Prices checked on 5 December 2026 at Makers Electronics (Egypt). They can change.

| # | Item | Qty | Price (EGP) | Link |
|---|---|---|---|---|
| 1 | Arduino Nano ATmega328PU-TH with CH340G, USB Type-C | 1 | 235.00 | [Makers Electronics](https://makerselectronics.com/?p=459120) |
| 2 | HC-SR04 ultrasonic sensor, 3.3 V to 5 V | 2 | from 40.00 each | [Makers Electronics](https://makerselectronics.com/product/hc-sr04-ultrasonic-sensor-detector/) |
| 3 | SG90 micro servo, 180° | 1 | 75.00 | [Makers Electronics](https://makerselectronics.com/product/sg90-micro-servo-180-degree/) |
| 4 | Capacitor 470 µF 16 V, 10 × 18 mm | 1 | 1.50 | [Makers Electronics](https://makerselectronics.com/product/capacitor-470uf-16v-10x18mm/) |
| 5 | Jumper wire 20 cm, female to female (see concern 2) | 10 | 0.75 each | [Makers Electronics](https://makerselectronics.com/product/jumper-wire-20-cm-female-to-female-pin/) |
| 6 | MAZE M-210 USB-A to Type-C cable, 1 m | 1 | 55.00 | [Makers Electronics](https://makerselectronics.com/ar/product/maze-m-210-usb-a-charger-cable-to-ty/) |
| 7 | Red LED | 1 | not priced | |
| 8 | 220 Ω resistor | 1 | not priced | |

Approximate total for the priced items: 454 EGP (LED and resistor not included). The jumper quantity of 10 dates from the one-sensor design and may not be enough.

Alternatives:

| Part | Store | Price (EGP) | Link |
|---|---|---|---|
| Arduino Nano V3.0 CH340, mini-USB, no cable | Lampatronics | 235.00 | [Link](https://lampatronics.com/?p=22631) |
| HC-SR04 sensor | Maamoon | 50.00 | [Link](https://www.maamoon.com/product-page/hc-sr04-4-pin-ultrasonic-sensor) |
| SG90 servo | Maamoon | 125.00 | [Link](https://www.maamoon.com/product-page/sg90-9g-micro-servo-motor) |

With the mini-USB Nano, use a USB-A to mini-USB cable instead of item 6. Confirm that the cable carries data, not only charging.

## Open electrical concerns

These apply to the documented design, not to observed failures of the built unit. Check them before rebuilding the circuit.

1. **Not enough pins.** Four connections need 5 V (two sensors, servo, capacitor) but the Nano header has one 5V pin. Five grounds (two sensors, servo, capacitor, LED) must share two GND pins. A breadboard, protoboard, splitter or soldered joint is needed, and none is in the list.
2. **Wrong jumper type for the servo.** The SG90 lead normally ends in a female plug, so female-to-female wires cannot connect it to the Nano pins. Male-to-female or male-to-male links are needed.
3. **Capacitor mounting is undefined.** No position or connection method is documented.
4. **Current through the Nano.** On common Nano designs the 5V pin is fed from USB through a diode rated about 500 mA. An SG90 can draw more when stalled. The capacitor helps with short spikes only, and a larger adapter does not remove the diode limit. Clone boards vary.
5. **Controller resets.** The capacitor is intended to prevent resets at servo start-up. No measurement of this is recorded.
6. **No power adapter is listed**, only a cable.
