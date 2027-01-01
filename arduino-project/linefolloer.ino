#include <Arduino.h>
// Line follower v4: right motor direction reversed
// Both sensors sit OVER the black line.

const int LEFT_IR = 2, RIGHT_IR = 3;
const int ENA = 5, IN1 = 8, IN2 = 9;     // left motor
const int ENB = 6, IN3 = 10, IN4 = 11;   // right motor

const int BLACK = HIGH;  // change to LOW if it moves on white instead
const int SPEED = 180;   // 0-255

void setup() {
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  int outputs[] = {ENA, IN1, IN2, ENB, IN3, IN4};
  for (int pin : outputs) pinMode(pin, OUTPUT);

  // Both motors drive the robot forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void loop() {
  bool left = digitalRead(LEFT_IR) == BLACK;
  bool right = digitalRead(RIGHT_IR) == BLACK;

  // Both black: forward. One black: turn towards it. Both white: stop.
  // A motor runs only if its opposite sensor sees black.
  analogWrite(ENA, right ? SPEED : 0);
  analogWrite(ENB, left ? SPEED : 0);
}