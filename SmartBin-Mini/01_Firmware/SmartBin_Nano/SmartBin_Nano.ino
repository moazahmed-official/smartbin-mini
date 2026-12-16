/*
  Smart Automatic Trash Bin MINI - Rev G "Monolith Nano" firmware
  Board : Arduino Nano (ATmega328P) or Uno
  Parts : HC-SR04 (TRIG D5, ECHO D6), SG90/MG90S servo (SIG D9)

  Behaviour
    CLOSED  -> hand within DETECT_CM  -> OPENING (smooth sweep)
    OPEN    -> hold HOLD_MS; timer restarts while a hand is still detected
    CLOSING -> smooth sweep; if a hand appears again it re-opens
    The servo is detached while closed: the lid is held shut by gravity
    (lid CoM is ~38 mm in front of the hinge), so the servo draws no c  Rev G = DIRECT DRIVE: the servo shaft is the hinge axis (shaft points +X, to the right), lid travel = 80 deg.
  Wiring (all dupont, no soldering): HC-SR04 VCC->5V, GND->GND, TRIG->D5, ECHO->D6 (5 V logic, no divider)
                                      SG90 orange->D9, red->5V, brown->GND; 470 uF across servo 5V/GND.
  Calibration (once, BEFORE fitting the lid):
    1. Clip the SG90 into the barrel (no horn yet). Set CAL_MODE to 1, upload, Serial Monitor @115200, "Newline".
    2. The servo goes to 90 deg (= CLOSED_ANGLE). Push a horn from the servo bag (any up to 32 mm span) into the 45-degree slots of the lid's right disc,
       then fit the lid CLOSED: horn hub onto the spline, left disc over the printed pin. Drive the horn screw
       through the hole in the right disc.
    3. Type 10 + Enter: the lid should open ~80 deg. If it pushes DOWN instead, use 170.
    4. Put that value in OPEN_ANGLE, fine-tune CLOSED_ANGLE so the lid just rests (no buzz), CAL_MODE 0, upload.
buzz), CAL_MODE 0, upload.
*/
#include <Servo.h>

#define CAL_MODE 0

const uint8_t PIN_TRIG  = 5;
const uint8_t PIN_ECHO  = 6;
const uint8_t PIN_SERVO = 9;

int  CLOSED_ANGLE = 90;         // <-- from calibration
int  OPEN_ANGLE   = 10;         // <-- 10 or 170, see calibration (Rev G: shaft points +X)
const float    DETECT_CM   = 15.0;  // trigger distance (15-25 cm recommended)
const float    MIN_CM      = 2.0;   // ignore readings closer than this (noise)
const uint32_t HOLD_MS     = 4000;  // time the lid stays open (3-5 s)
const uint16_t STEP_MS     = 12;    // sweep speed: ms per degree (opening)
const uint16_t STEP_MS_CL  = 18;    // closing is slower (quieter)
const uint8_t  CONFIRM     = 2;     // consecutive detections required

Servo lid;
enum State { CLOSED, OPENING, OPEN, CLOSING };
State state = CLOSED;
int   curAngle;
uint32_t tState = 0, tStep = 0;
uint8_t hits = 0;

float readOnceCm() {
  digitalWrite(PIN_TRIG, LOW);  delayMicroseconds(3);
  digitalWrite(PIN_TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);
  unsigned long us = pulseIn(PIN_ECHO, HIGH, 25000UL);   // ~4 m timeout
  if (us == 0) return 999.0;
  return us / 58.0;
}

float readCm() {                      // median of 5 -> rejects ultrasonic spikes
  float v[5];
  for (uint8_t i = 0; i < 5; i++) { v[i] = readOnceCm(); delay(8); }
  for (uint8_t i = 1; i < 5; i++) { float k = v[i]; int8_t j = i - 1;
    while (j >= 0 && v[j] > k) { v[j + 1] = v[j]; j--; } v[j + 1] = k; }
  return v[2];
}

bool handPresent() {
  float d = readCm();
  bool h = (d > MIN_CM && d < DETECT_CM);
  if (h) { if (hits < 10) hits++; } else hits = 0;
  return hits >= CONFIRM;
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
  pinMode(PIN_TRIG, OUTPUT); pinMode(PIN_ECHO, INPUT);
#if CAL_MODE
  curAngle = 90; attachServo(); lid.write(90);
  Serial.println(F("CAL MODE: horn horizontal -> front. Type an angle 0-180 + Enter."));
#else
  curAngle = CLOSED_ANGLE; attachServo(); lid.write(CLOSED_ANGLE);
  delay(600); lid.detach();
  Serial.println(F("Smart bin ready."));
#endif
}

void loop() {
#if CAL_MODE
  if (Serial.available()) {
    int a = Serial.parseInt();
    if (a >= 0 && a <= 180) { lid.write(a); Serial.print(F("angle = ")); Serial.print(a);
      Serial.print(F("   distance = ")); Serial.print(readCm()); Serial.println(F(" cm")); }
    while (Serial.available()) Serial.read();
  }
  return;
#endif
  // the sensor is not polled while opening (sweep must stay smooth); it is polled in every other state
  bool hand = (state == OPENING) ? false : handPresent();
  switch (state) {
    case CLOSED:
      if (hand) { attachServo(); tStep = millis(); state = OPENING; Serial.println(F("open")); }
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
      }
      break;
  }
  delay(15);
}
