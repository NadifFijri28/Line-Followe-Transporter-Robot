// config.ino
#ifndef CONFIG_INO
#define CONFIG_INO

#include <ESP32Servo.h>  // Gunakan ESP32Servo untuk ESP32

// Motor Driver Pins
const int leftMotorPWM = 12;
const int leftMotorIN1 = 13;
const int leftMotorIN2 = 14;
const int rightMotorPWM = 25;
const int rightMotorIN1 = 26;
const int rightMotorIN2 = 27;

// 5-channel IR Sensor Pins
const int irSensorPins[] = {32, 33, 34, 35, 36};

// Ultrasonic Sensor Pins
const int ultrasonicTrigPin = 5;
const int ultrasonicEchoPin = 18;

// Servo Pins
const int gripperServoPin = 19;
const int lifterServoPin = 21;

// Constants
const int motorSpeed = 200;
const int objectDistanceThreshold = 15;
const int lineLostThreshold = 3000;

// Servo angle constants
const int GRIPPER_OPEN = 0;
const int GRIPPER_CLOSED = 90;
const int LIFTER_DOWN = 0;
const int LIFTER_UP = 90;

float KP = 0.8;
float KD = 0.3;
int lastError = 0;

void initConfig() {
  // Initialize Motor Pins
  pinMode(leftMotorPWM, OUTPUT);
  pinMode(leftMotorIN1, OUTPUT);
  pinMode(leftMotorIN2, OUTPUT);
  pinMode(rightMotorPWM, OUTPUT);
  pinMode(rightMotorIN1, OUTPUT);
  pinMode(rightMotorIN2, OUTPUT);
  
  // Initialize IR Sensors
  for (int i = 0; i < 5; i++) {
    pinMode(irSensorPins[i], INPUT);
  }
  
  // Initialize Ultrasonic
  pinMode(ultrasonicTrigPin, OUTPUT);
  pinMode(ultrasonicEchoPin, INPUT);
  
  Serial.println("✅ Configuration Initialized");
}

#endif