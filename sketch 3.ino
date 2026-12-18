/*
  Project 3: Obstacle-Avoider Autonomous Mobile Robot
  Controller: Arduino Uno
  Sensors: 3 x HC-SR04 (front, left, right)
  Motor driver: L298N
  Motors: 2 DC geared motors

  Wiring:
  Front HC-SR04: TRIG D2, ECHO D4
  Left  HC-SR04: TRIG A1, ECHO A2
  Right HC-SR04: TRIG A3, ECHO A4

  L298N: ENA D9, IN1 D8, IN2 D10, IN3 D11, IN4 D12, ENB D3
*/

const byte FRONT_TRIG = 2;
const byte FRONT_ECHO = 4;
const byte LEFT_TRIG  = A1;
const byte LEFT_ECHO  = A2;
const byte RIGHT_TRIG = A3;
const byte RIGHT_ECHO = A4;

const byte ENA = 9;   // PWM: left motor speed
const byte IN1 = 8;
const byte IN2 = 10;
const byte IN3 = 11;
const byte IN4 = 12;
const byte ENB = 3;   // PWM: right motor speed

const int MOTOR_SPEED = 150;       // 0-255; tune for your rover
const int SAFE_DISTANCE_CM = 20;   // stopping/turning threshold
const unsigned long ECHO_TIMEOUT_US = 25000UL;

long readDistanceCm(byte trigPin, byte echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(3);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0) return 400;

  return (long)(duration * 0.0343 / 2.0);
}

void setMotorSpeeds(int leftSpeed, int rightSpeed) {
  analogWrite(ENA, constrain(leftSpeed, 0, 255));
  analogWrite(ENB, constrain(rightSpeed, 0, 255));
}

void stopRobot() {
  setMotorSpeeds(0, 0);
}

void moveForward() {
  // Left motor forward
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);

  // Right motor forward
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  setMotorSpeeds(MOTOR_SPEED, MOTOR_SPEED);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  setMotorSpeeds(MOTOR_SPEED, MOTOR_SPEED);
}

void pivotRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  setMotorSpeeds(MOTOR_SPEED, MOTOR_SPEED);
  delay(350);
  stopRobot();
  delay(100);
}

void pivotLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  setMotorSpeeds(MOTOR_SPEED, MOTOR_SPEED);
  delay(350);
  stopRobot();
  delay(100);
}

void turnAround() {
  pivotRight();
  pivotRight();
}

void setup() {
  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(LEFT_TRIG, OUTPUT);
  pinMode(LEFT_ECHO, INPUT);
  pinMode(RIGHT_TRIG, OUTPUT);
  pinMode(RIGHT_ECHO, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600);
  stopRobot();
  delay(500);
}

void loop() {
  long frontCm = readDistanceCm(FRONT_TRIG, FRONT_ECHO);
  delay(50);
  long leftCm = readDistanceCm(LEFT_TRIG, LEFT_ECHO);
  delay(50);
  long rightCm = readDistanceCm(RIGHT_TRIG, RIGHT_ECHO);
  delay(50);

  Serial.print("Front: "); Serial.print(frontCm);
  Serial.print(" cm | Left: "); Serial.print(leftCm);
  Serial.print(" cm | Right: "); Serial.print(rightCm);
  Serial.println(" cm");

  if (rightCm > SAFE_DISTANCE_CM) {
    stopRobot();
    delay(100);
    pivotRight();
    moveForward();
  }
  else if (frontCm > SAFE_DISTANCE_CM) {
    moveForward();
  }
  else if (leftCm > SAFE_DISTANCE_CM) {
    stopRobot();
    delay(100);
    pivotLeft();
    moveForward();
  }
  else {
    stopRobot();
    delay(150);
    moveBackward();
    delay(300);
    stopRobot();
    delay(100);
    turnAround();
    moveForward();
  }

  delay(50);
}
