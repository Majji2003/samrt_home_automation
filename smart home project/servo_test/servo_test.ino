#include <ESP32Servo.h>

Servo servo1;
Servo servo2;

void setup() {
  servo1.attach(26);  // Servo 1
   // Servo 2
}

void loop() {
  // Move both to 0°
  servo1.write(0);
  delay(500);

  // Move both to 90°
  servo1.write(90);
  delay(500);

 
}