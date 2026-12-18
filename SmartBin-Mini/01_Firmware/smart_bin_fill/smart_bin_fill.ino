/*
  Smart Automatic Trash Bin MINI - Rev G "Monolith Nano" firmware  (+ fill indicator)
  Board : Arduino Nano (ATmega328P) or Uno
  Parts : HC-SR04 #1 "hand" sensor (TRIG D7, ECHO D6)
          HC-SR04 #2 "fill" sensor (TRIG D4, ECHO D3)
          SG90/MG90S servo (SIG D9)
          bin-full LED (D10 -> 220 ohm -> LED -> GND)

  Behaviour
    CLOSED  -> hand within DETECT_CM  -> OPENING (smooth sweep)
    OPEN    -> hold HOLD_MS; timer restarts while a hand is still detected
    CLOSING -> smooth sweep; if a hand appears again it re-opens
    The servo is detached while closed: the lid is held shut by gravity
    (lid CoM is ~38 mm in front of the hinge), so the servo draws no current.
    Rev G = DIRECT DRIVE: the servo shaft is the hinge axis (shaft points +X, to the right).
    Commanded servo angles: CLOSED_ANGLE = 180, OPEN_ANGLE = 0.

  Fill indicator
    While the lid rests closed, the fill sensor measures the distance to the rubbish
    every FILL_EVERY_MS. Closer than FULL_CM for FILL_CONFIRM readings in a row -> LED on.
    The LED goes off again once the distance is back above FULL_CM + FULL_HYST_CM.
    The two sensors are fired one after the other, never together (reduces crosstalk).

  Wiring (all dupont, no soldering): HC-SR04 #1 VCC->5V, GND->GND, TRIG->D7, ECHO->D6 (5 V logic, no divider)
                                      HC-SR04 #2 VCC->5V, GND->GND, TRIG->D4, ECHO->D3
                                      SG90 orange->D9, red->5V, brown->GND; 470 uF across servo 5V/GND.
  Calibration mode (not needed for normal operation):
    1. Set CAL_MODE to 1, upload, open the Serial Monitor @115200 with "Newline".
    2. The servo goes to 90 deg. Type an angle 0-180 + Enter to move it there.
       Take care: a wrong angle can push the lid against its stop and stall the servo.
    3. The angles used by the finished build are CLOSED_ANGLE = 180 and OPEN_ANGLE = 0.
       Set CAL_MODE back to 0 and upload again for normal operation.
    In CAL_MODE the Serial Monitor also prints both sensor distances - use the fill value to check FULL_CM.
*/
#include <Servo.h>

#define CAL_MODE   0    // 1 = calibration mode (type angles in the Serial Monitor)
#define FILL_DEBUG 1    // 1 = print every fill-sensor reading (handy for tuning FULL_CM)

// ---- pins ----
const uint8_t PIN_TRIG1 = 7;     // hand sensor
const uint8_t PIN_ECHO1 = 6;
const uint8_t PIN_SERVO = 9;
const uint8_t PIN_TRIG2 = 4;     // fill sensor
const uint8_t PIN_ECHO2 = 3;
const uint8_t PIN_LED   = 10;    // bin-full LED, on/off only (Servo lib takes over PWM on D9/D10)

// ---- lid ----
int  CLOSED_ANGLE = 180;         // commanded servo angle with the lid closed
int  OPEN_ANGLE   = 0;           // commanded servo angle with the lid open
const float    DETECT_CM   = 15.0;  // trigger distance (15-25 cm recommended)
const float    MIN_CM      = 2.0;   // ignore readings closer than this (noise)
const uint32_t HOLD_MS     = 4000;  // time the lid stays open (3-5 s)
const uint16_t STEP_MS     = 12;    // sweep speed: ms per degree (opening)
const uint16_t STEP_MS_CL  = 18;    // closing is slower (quieter)
const uint8_t  CONFIRM     = 2;     // consecutive detections required

// ---- fill indicator ----
const float    FULL_CM         = 6.0;    // rubbish closer than this to the fill sensor = full
const float    FULL_HYST_CM    = 3.0;    // must read farther than FULL_CM + this to clear "full"
const uint32_t FILL_EVERY_MS   = 3000;   // time between fill measurements
const uint32_t FILL_SETTLE_MS  = 1500;   // wait after the lid closes so the rubbish can settle
const uint8_t  FILL_CONFIRM    = 3;      // consecutive readings needed to change the LED state

Servo lid;
enum State { CLOSED, OPENING, OPEN, CLOSING };
State state = CLOSED;
int   curAngle;
uint32_t tState = 0, tStep = 0;
uint8_t hits = 0;

bool     binFull   = false;
uint8_t  fillVotes = 0;
uint32_t tFill = 0, tClosed = 0;

float readOnceCm(uint8_t trig, uint8_t echo) {
  digitalWrite(trig, LOW);  delayMicroseconds(3);
  digitalWrite(trig, HIGH); delayMicroseconds(10);
  digitalWrite(trig, LOW);
  unsigned long us = pulseIn(echo, HIGH, 25000UL);   // ~4 m timeout
  if (us == 0) return 999.0;
  return us / 58.0;
}

// median of n samples (n <= 5) -> rejects ultrasonic spikes; gapMs = pause between pings
float readCm(uint8_t trig, uint8_t echo, uint8_t n, uint8_t gapMs) {
  float v[5];
  if (n > 5) n = 5;
  if (n == 0) n = 1;
  for (uint8_t i = 0; i < n; i++) { v[i] = readOnceCm(trig, echo); delay(gapMs); }
  for (uint8_t i = 1; i < n; i++) { float k = v[i]; int8_t j = i - 1;
    while (j >= 0 && v[j] > k) { v[j + 1] = v[j]; j--; } v[j + 1] = k; }
  return v[n / 2];
}

bool handPresent() {
  float d = readCm(PIN_TRIG1, PIN_ECHO1, 5, 8);
  bool h = (d > MIN_CM && d < DETECT_CM);
  if (h) { if (hits < 10) hits++; } else hits = 0;
  return hits >= CONFIRM;
}

// Only called while the lid is closed and at rest. The read blocks, so the hand sensor is not polled meanwhile.
// The longer gap lets the HC-SR04 finish each cycle before the next ping.
void checkFill() {
  float d = readCm(PIN_TRIG2, PIN_ECHO2, 5, 30);
#if FILL_DEBUG
  Serial.print(F("fill dist = ")); Serial.print(d); Serial.println(F(" cm"));
#endif
  // hysteresis: needs a clearly different reading to flip, and FILL_CONFIRM in a row
  bool disagree = binFull ? (d > FULL_CM + FULL_HYST_CM) : (d < FULL_CM);
  if (!disagree) { fillVotes = 0; return; }
  if (++fillVotes >= FILL_CONFIRM) {
    fillVotes = 0;
    binFull = !binFull;
    digitalWrite(PIN_LED, binFull ? HIGH : LOW);
    Serial.println(binFull ? F("bin FULL") : F("bin ok"));
  }
}

void attachServo() { if (!lid.attached()) { lid.write(curAngle); lid.attach(PIN_SERVO); } }

bool stepToward(int target, uint16_t stepMs) {   // time-based sweep, returns true at target
  uint32_t n = (millis() - tStep) / stepMs;
  if (n == 0) return curAngle == target;
  tStep += n * stepMs;
  int d = target - curAngle;
  if (abs(d) <= (int)n) curAngle = target; else curAngle += (d > 0 ? (int)n : -(int)n);
  lid.write(curAngle);
  return curAngle == target;
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG1, OUTPUT); pinMode(PIN_ECHO1, INPUT);
  pinMode(PIN_TRIG2, OUTPUT); pinMode(PIN_ECHO2, INPUT);
  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, HIGH); delay(300); digitalWrite(PIN_LED, LOW);   // LED self-test
#if CAL_MODE
  curAngle = 90; attachServo(); lid.write(90);
  Serial.println(F("CAL MODE: horn horizontal -> front. Type an angle 0-180 + Enter."));
#else
  curAngle = CLOSED_ANGLE; attachServo(); lid.write(CLOSED_ANGLE);
  delay(600); lid.detach();
  tClosed = millis();
  Serial.println(F("Smart bin ready."));
#endif
}

void loop() {
#if CAL_MODE
  if (Serial.available()) {
    int a = Serial.parseInt();
    if (a >= 0 && a <= 180) { lid.write(a); Serial.print(F("angle = ")); Serial.print(a);
      Serial.print(F("   hand = ")); Serial.print(readCm(PIN_TRIG1, PIN_ECHO1, 5, 8));
      Serial.print(F(" cm   fill = ")); Serial.print(readCm(PIN_TRIG2, PIN_ECHO2, 5, 30));
      Serial.println(F(" cm")); }
    while (Serial.available()) Serial.read();
  }
  return;
#endif
  // the sensor is not polled while opening (sweep must stay smooth); it is polled in every other state
  bool hand = (state == OPENING) ? false : handPresent();
  switch (state) {
    case CLOSED:
      if (hand) { attachServo(); tStep = millis(); state = OPENING; Serial.println(F("open")); }
      else if (millis() - tClosed > FILL_SETTLE_MS && millis() - tFill >= FILL_EVERY_MS) {
        tFill = millis();
        checkFill();                                     // lid at rest, nobody near -> measure fill level
      }
      break;
    case OPENING:
      if (stepToward(OPEN_ANGLE, STEP_MS)) { state = OPEN; tState = millis(); }
      break;
    case OPEN:
      if (hand) tState = millis();                       // keep open while hand is there
      if (millis() - tState > HOLD_MS) { tStep = millis(); state = CLOSING; Serial.println(F("close")); }
      break;
    case CLOSING:
      if (hand) { tStep = millis(); state = OPENING; break; }               // safety: re-open
      if (stepToward(CLOSED_ANGLE, STEP_MS_CL)) {
        delay(300); lid.detach(); state = CLOSED;          // gravity holds the lid
        tClosed = millis();                                // start the fill-settle timer
      }
      break;
  }
  delay(15);
}
