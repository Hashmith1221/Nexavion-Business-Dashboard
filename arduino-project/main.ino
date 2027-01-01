#include <Arduino.h>
// Line follower: black line on white background
// Arduino Uno + L298N + 2 IR sensors + 2 DC gear motors

const int LEFT_IR  = 2;
const int RIGHT_IR = 3;

const int ENA = 5;   // left motor speed (PWM)
const int IN1 = 8;
const int IN2 = 9;

const int ENB = 6;   // right motor speed (PWM)
const int IN3 = 10;
const int IN4 = 11;

// Most IR modules give HIGH on black and LOW on white.
// If yours is the opposite, change this to LOW.
const int BLACK = HIGH;

const int BASE_SPEED = 150;  // 0-255
const int TURN_SPEED = 160;  // 0-255

void setup() {
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  setMotors(0, 0);
  delay(2000);  // time to place the robot on the track
}

void loop() {
  bool leftOnBlack  = digitalRead(LEFT_IR) == BLACK;
  bool rightOnBlack = digitalRead(RIGHT_IR) == BLACK;

  if (!leftOnBlack && !rightOnBlack) {
    setMotors(BASE_SPEED, BASE_SPEED);    // line is between sensors: forward
  } else if (leftOnBlack && !rightOnBlack) {
    setMotors(-TURN_SPEED, TURN_SPEED);   // turn left
  } else if (!leftOnBlack && rightOnBlack) {
    setMotors(TURN_SPEED, -TURN_SPEED);   // turn right
  } else {
    setMotors(0, 0);                      // both on black: stop
  }
}

// Positive = forward, negative = backward, 0 = stop
void setMotors(int left, int right) {
  driveMotor(ENA, IN1, IN2, left);
  driveMotor(ENB, IN3, IN4, right);
}

void driveMotor(int en, int inA, int inB, int speed) {
  digitalWrite(inA, speed > 0 ? HIGH : LOW);
  digitalWrite(inB, speed < 0 ? HIGH : LOW);
  analogWrite(en, abs(speed));
}