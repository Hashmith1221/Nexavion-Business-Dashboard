#include <Arduino.h>
// Line follower v2: motor test + automatic sensor detection
// START with BOTH sensors on WHITE, black line between them.

const int LEFT_IR = 2, RIGHT_IR = 3;
const int ENA = 5, IN1 = 8, IN2 = 9;     // left motor
const int ENB = 6, IN3 = 10, IN4 = 11;   // right motor

const int SPEED = 200;  // 0-255

int leftWhite, rightWhite;

void setup() {
  Serial.begin(9600);
  pinMode(LEFT_IR, INPUT);
  pinMode(RIGHT_IR, INPUT);
  int outputs[] = {ENA, IN1, IN2, ENB, IN3, IN4};
  for (int pin : outputs) pinMode(pin, OUTPUT);

  delay(2000);

  // Motor test
  Serial.println("Left motor forward");
  setMotors(SPEED, 0);
  delay(1500);
  Serial.println("Right motor forward");
  setMotors(0, SPEED);
  delay(1500);
  setMotors(0, 0);
  delay(1000);

  // Whatever the sensors read now is "white"
  leftWhite = digitalRead(LEFT_IR);
  rightWhite = digitalRead(RIGHT_IR);
}

void loop() {
  int l = digitalRead(LEFT_IR);
  int r = digitalRead(RIGHT_IR);
  bool leftBlack = l != leftWhite;
  bool rightBlack = r != rightWhite;

  Serial.print("L=");
  Serial.print(l);
  Serial.print("  R=");
  Serial.println(r);

  if (!leftBlack && !rightBlack)      setMotors(SPEED, SPEED);   // forward
  else if (leftBlack && !rightBlack)  setMotors(-SPEED, SPEED);  // left
  else if (!leftBlack && rightBlack)  setMotors(SPEED, -SPEED);  // right
  else                                setMotors(0, 0);           // stop

  delay(20);
}

void setMotors(int left, int right) {
  driveMotor(ENA, IN1, IN2, left);
  driveMotor(ENB, IN3, IN4, right);
}

void driveMotor(int en, int inA, int inB, int speed) {
  digitalWrite(inA, speed > 0 ? HIGH : LOW);
  digitalWrite(inB, speed < 0 ? HIGH : LOW);
  analogWrite(en, abs(speed));
}