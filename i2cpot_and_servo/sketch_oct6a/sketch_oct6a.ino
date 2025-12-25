#include <Servo.h>

static const int ESC_PIN = 9;           // signal wire from ESC -> pin 9
static const int MIN_US  = 1670;        // typical idle (us)
static const int MAX_US  = 2000;        // typical full throttle (us)
// If your ESC uses 1100–1900 us or similar, set those here.

static const int RAMP_STEP_US = 1;      // microsecond step size per update
static const int RAMP_DELAY_MS = 30;    // delay between steps (sets ramp rate)
static const int DWELL_MS = 200;       // pause at ends

Servo esc;

void armESC() {
  // Send idle for a few seconds to arm (many ESCs need this)
  for (int i = 0; i < 300; ++i) {       // ~3 seconds
    esc.writeMicroseconds(MIN_US);
    delay(10);
  }
}

void setup() {
  // Optional: open Serial for messages
  Serial.begin(9600);
  delay(1000);
  Serial.println(F("ESC sweep starting. REMOVE PROP, secure motor."));

  esc.attach(ESC_PIN, MIN_US, MAX_US);  // constrain outputs to our range
  armESC();
  Serial.println(("Armed at idle."));
}

void loop() {
  // Sweep up
  for (int us = MIN_US; us <= MAX_US; us += RAMP_STEP_US) {
    esc.writeMicroseconds(us);
    Serial.println(us);
    delay(RAMP_DELAY_MS);
  }
  delay(DWELL_MS);

  // Sweep down
  for (int us = MAX_US; us >= MIN_US; us -= RAMP_STEP_US) {
    esc.writeMicroseconds(us);
    Serial.println(us);
    delay(RAMP_DELAY_MS);
  }
  delay(DWELL_MS);
}
