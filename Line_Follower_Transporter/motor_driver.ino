// motor_driver.ino
#ifndef MOTOR_DRIVER_INO
#define MOTOR_DRIVER_INO

#include <Arduino.h>

class MotorDriver {
public:
  void init();
  void moveForward(int speed);
  void moveBackward(int speed);
  void turnLeft(int speed);
  void turnRight(int speed);
  void stop();
  void smoothTurn(int leftSpeed, int rightSpeed);
};

MotorDriver motorDriver;

void MotorDriver::init() {
  stop();
  Serial.println("✅ Motor Driver Initialized");
}

void MotorDriver::moveForward(int speed) {
  digitalWrite(leftMotorIN1, HIGH);
  digitalWrite(leftMotorIN2, LOW);
  digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(leftMotorPWM, speed);
  analogWrite(rightMotorPWM, speed);
}

void MotorDriver::moveBackward(int speed) {
  digitalWrite(leftMotorIN1, LOW);
  digitalWrite(leftMotorIN2, HIGH);
  digitalWrite(rightMotorIN1, LOW);
  digitalWrite(rightMotorIN2, HIGH);
  analogWrite(leftMotorPWM, speed);
  analogWrite(rightMotorPWM, speed);
}

void MotorDriver::turnLeft(int speed) {
  digitalWrite(leftMotorIN1, LOW);
  digitalWrite(leftMotorIN2, HIGH);
  digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(leftMotorPWM, speed);
  analogWrite(rightMotorPWM, speed);
}

void MotorDriver::turnRight(int speed) {
  digitalWrite(leftMotorIN1, HIGH);
  digitalWrite(leftMotorIN2, LOW);
  digitalWrite(rightMotorIN1, LOW);
  digitalWrite(rightMotorIN2, HIGH);
  analogWrite(leftMotorPWM, speed);
  analogWrite(rightMotorPWM, speed);
}

void MotorDriver::stop() {
  analogWrite(leftMotorPWM, 0);
  analogWrite(rightMotorPWM, 0);
  digitalWrite(leftMotorIN1, LOW);
  digitalWrite(leftMotorIN2, LOW);
  digitalWrite(rightMotorIN1, LOW);
  digitalWrite(rightMotorIN2, LOW);
}

void MotorDriver::smoothTurn(int leftSpeed, int rightSpeed) {
  digitalWrite(leftMotorIN1, HIGH);
  digitalWrite(leftMotorIN2, LOW);
  digitalWrite(rightMotorIN1, HIGH);
  digitalWrite(rightMotorIN2, LOW);
  analogWrite(leftMotorPWM, leftSpeed);
  analogWrite(rightMotorPWM, rightSpeed);
}

#endif