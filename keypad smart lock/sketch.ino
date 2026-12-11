#include <Servo.h>

Servo lockServo;

void setup() {
  lockServo.attach(10); // Attach servo signal to pin D10
}

void loop() {
  // Move to Locked position (0 degrees)
  lockServo.write(0);
  delay(1500);

  // Move to Unlocked position (90 degrees)
  lockServo.write(90);
  delay(1500);
}