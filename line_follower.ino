// line_follower.ino
#ifndef LINE_FOLLOWER_INO
#define LINE_FOLLOWER_INO

#include <Arduino.h>
#include "config.ino"

// Forward declarations from motor_driver
void maju(int spd);
void belokKiri(int spd);
void belokKanan(int spd);
void berhenti();
void kendalikanMotor(int leftSpeed, int rightSpeed);

// PID variables (dideklarasikan sebagai extern, definisi di file utama)
extern float error;
extern float lastError;
extern float integral;
extern float derivative;
extern int pidValue;

void initLineFollower() {
  pinMode(S1, INPUT);
  pinMode(S2, INPUT);
  pinMode(S3, INPUT);
  pinMode(S4, INPUT);
  pinMode(S5, INPUT);
}

void bacaSensorGaris() {
  sensor[0] = digitalRead(S1);
  sensor[1] = digitalRead(S2);
  sensor[2] = digitalRead(S3);
  sensor[3] = digitalRead(S4);
  sensor[4] = digitalRead(S5);
}

int hitungError() {
  bacaSensorGaris();
  
  // Improved error calculation with weighted values
  if (sensor[0] == 0 && sensor[1] == 1 && sensor[2] == 1 && sensor[3] == 1 && sensor[4] == 1)
    return -4; // Very left
  else if (sensor[0] == 0 && sensor[1] == 0 && sensor[2] == 1 && sensor[3] == 1 && sensor[4] == 1)
    return -3; // Left
  else if (sensor[0] == 1 && sensor[1] == 0 && sensor[2] == 1 && sensor[3] == 1 && sensor[4] == 1)
    return -2; // Slightly left
  else if (sensor[0] == 1 && sensor[1] == 0 && sensor[2] == 0 && sensor[3] == 1 && sensor[4] == 1)
    return -1; // Very slightly left
  else if (sensor[0] == 1 && sensor[1] == 1 && sensor[2] == 0 && sensor[3] == 1 && sensor[4] == 1)
    return 0; // Center
  else if (sensor[0] == 1 && sensor[1] == 1 && sensor[2] == 0 && sensor[3] == 0 && sensor[4] == 1)
    return 1; // Very slightly right
  else if (sensor[0] == 1 && sensor[1] == 1 && sensor[2] == 1 && sensor[3] == 0 && sensor[4] == 1)
    return 2; // Slightly right
  else if (sensor[0] == 1 && sensor[1] == 1 && sensor[2] == 1 && sensor[3] == 0 && sensor[4] == 0)
    return 3; // Right
  else if (sensor[0] == 1 && sensor[1] == 1 && sensor[2] == 1 && sensor[3] == 1 && sensor[4] == 0)
    return 4; // Very right
  else if (sensor[0] == 0 && sensor[1] == 0 && sensor[2] == 0 && sensor[3] == 0 && sensor[4] == 0)
    return 0; // All black - intersection
  else
    return lastError; // Use last error if line lost
}

void ikutiGarisPID() {
  error = hitungError();
  
  // Reset integral at intersections or when error is large
  if (abs(error) >= 4) {
    integral = 0;
  } else {
    integral += error;
  }
  
  // Limit integral to prevent windup
  integral = constrain(integral, -50, 50);
  
  derivative = error - lastError;
  pidValue = (KP * error) + (KI * integral) + (KD * derivative);
  
  lastError = error;
  
  // Calculate motor speeds
  int leftSpeed = BASE_SPEED - pidValue;
  int rightSpeed = BASE_SPEED + pidValue;
  
  // Constrain speeds to valid range
  leftSpeed = constrain(leftSpeed, MIN_SPEED, MAX_SPEED);
  rightSpeed = constrain(rightSpeed, MIN_SPEED, MAX_SPEED);
  
  kendalikanMotor(leftSpeed, rightSpeed);
}

void ikutiGaris() {
  // Use PID for smoother line following
  ikutiGarisPID();
}

bool deteksiSimpang() {
  bacaSensorGaris();
  return (sensor[0] == 0 && sensor[1] == 0 && sensor[2] == 0 && 
          sensor[3] == 0 && sensor[4] == 0);
}

bool deteksiBelokanKiri() {
  bacaSensorGaris();
  return (sensor[0] == 0 && sensor[1] == 0 && sensor[2] == 1);
}

bool deteksiBelokanKanan() {
  bacaSensorGaris();
  return (sensor[2] == 1 && sensor[3] == 0 && sensor[4] == 0);
}

#endif