#include <AccelStepper.h>
 
#define STEP_PIN    PA0
#define DIR_PIN     PB0
#define ENABLE_PIN  PB12
 
const long  STEPS_PER_REV = 200;    // 200 full steps x 16 microsteps
const float MAX_SPEED     = 125.0;  // steps/s (start low, raise later)
const float ACCEL         = 200.0;  // steps/s^2
 
AccelStepper motor(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);
 
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(ENABLE_PIN, OUTPUT);
  digitalWrite(ENABLE_PIN, LOW);     // enable driver
 
  motor.setMaxSpeed(MAX_SPEED);
  motor.setAcceleration(ACCEL);
  motor.setCurrentPosition(0);
 
  delay(500);
}
 
// Move to an absolute position and wait (with acceleration ramp)
void goTo(long target) {
  motor.moveTo(target);
  motor.runToPosition();
  delay(500);
}
 
void loop() {
  digitalWrite(LED_BUILTIN, LOW);    // LED on (active LOW)
 
  goTo(STEPS_PER_REV);               // +1 rev
  goTo(0);                           // back to start
  goTo(-STEPS_PER_REV);              // -1 rev
  goTo(0);                           // back to start
 
  digitalWrite(LED_BUILTIN, HIGH);   // LED off
 
  // Short move test: too short to reach full speed (triangle profile)
  goTo(25);
  goTo(0);
 
  delay(2000);
}