#include <Arduino.h>
const int IR_PIN    = 2;
const int RED_LED   = 8;
const int GREEN_LED = 9;

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
}

void loop() {
  // Most IR modules output LOW when an object is detected
  bool detected = (digitalRead(IR_PIN) == LOW);

  digitalWrite(RED_LED, detected ? HIGH : LOW);
  digitalWrite(GREEN_LED, detected ? LOW : HIGH);

  delay(50);
}