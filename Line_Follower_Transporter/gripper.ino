// gripper.ino
#ifndef GRIPPER_INO
#define GRIPPER_INO

#include <ESP32Servo.h>  // Gunakan ESP32Servo untuk ESP32

Servo gripperServo;
Servo lifterServo;
bool isGripping = false;
bool isLifted = false;

// DEKLARASI FUNGSI DITAMBAHKAN DI AWAL
void openGripper();
void closeGripper();
void liftGripper();
void lowerGripper();
bool isObjectGripped();
bool isGripperLifted();

void initGripper() {
  // ESP32Servo allows more flexible pin assignment and better ESP32 support
  gripperServo.attach(gripperServoPin);
  lifterServo.attach(lifterServoPin);
  
  // Posisi awal
  openGripper();
  lowerGripper();
  
  Serial.println("✅ Gripper System Initialized with ESP32Servo");
}

void openGripper() {
  gripperServo.write(GRIPPER_OPEN);     // Buka gripper
  delay(500);
  isGripping = false;
  Serial.println("🔄 Gripper Opened");
}

void closeGripper() {
  gripperServo.write(GRIPPER_CLOSED);    // Tutup gripper
  delay(500);
  isGripping = true;
  Serial.println("🎯 Gripper Closed - Object Gripped");
}

void liftGripper() {
  lifterServo.write(LIFTER_UP);     // Angkat gripper
  delay(1000);
  isLifted = true;
  Serial.println("⬆️ Gripper Lifted");
}

void lowerGripper() {
  lifterServo.write(LIFTER_DOWN);      // Turunkan gripper
  delay(1000);
  isLifted = false;
  Serial.println("⬇️ Gripper Lowered");
}

bool isObjectGripped() {
  return isGripping;
}

bool isGripperLifted() {
  return isLifted;
}

#endif