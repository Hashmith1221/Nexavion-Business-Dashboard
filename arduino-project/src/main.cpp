#include <Arduino.h>
// Arduino UNO: LED blinks until the IR sensor detects an object

const int IR_PIN  = 2;   // IR sensor OUT
const int LED_PIN = 8;   // LED (+) through a 220 ohm resistor

const int DETECTED = LOW;               // most IR modules output LOW on detection
const unsigned long BLINK_MS = 500;     // blink speed in milliseconds

unsigned long lastToggle = 0;
bool ledState = LOW;

void setup() {
  pinMode(IR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  if (digitalRead(IR_PIN) == DETECTED) {
    ledState = LOW;                     // object present: LED off
  } else if (millis() - lastToggle >= BLINK_MS) {
    lastToggle = millis();              // no object: keep blinking
    ledState = !ledState;
  }
  digitalWrite(LED_PIN, ledState);
}
