// gripper.ino
#ifndef GRIPPER_INO
#define GRIPPER_INO

#include <ESP32Servo.h>
#include "config.ino"

// Declare servo objects
Servo servoJepitKiri;
Servo servoJepitKanan;
Servo servoAngkatKiri;
Servo servoAngkatKanan;

// Function declarations
void gripperSiap();
void gripperAmbil();
void gripperLepas();

void initGripper() {
  servoJepitKiri.attach(SERVO_JEPIT_KIRI);
  servoJepitKanan.attach(SERVO_JEPIT_KANAN);
  servoAngkatKiri.attach(SERVO_ANGKAT_KIRI);
  servoAngkatKanan.attach(SERVO_ANGKAT_KANAN);

  gripperSiap();
}

void gripperSiap() {
  servoJepitKiri.write(90);
  servoJepitKanan.write(90);
  servoAngkatKiri.write(0);
  servoAngkatKanan.write(180);
  delay(500);
}

void gripperAmbil() {
  // Jepit objek
  servoJepitKiri.write(60);
  servoJepitKanan.write(120);
  delay(500);

  // Angkat
  servoAngkatKiri.write(60);
  servoAngkatKanan.write(120);
  delay(500);
}

void gripperLepas() {
  // Turunkan
  servoAngkatKiri.write(0);
  servoAngkatKanan.write(180);
  delay(500);

  // Lepas
  servoJepitKiri.write(90);
  servoJepitKanan.write(90);
  delay(500);
}

#endif 