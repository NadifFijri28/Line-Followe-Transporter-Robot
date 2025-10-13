// config.ino
#ifndef CONFIG_INO
#define CONFIG_INO

#include <ESP32Servo.h>

// === PIN SENSOR GARIS (5 sensor IR digital) ===
#define S1 32
#define S2 33
#define S3 34
#define S4 35
#define S5 36

// === PIN MOTOR DRIVER ===
#define ENA 25
#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12
#define ENB 13

// === PIN SERVO GRIPPER ===
#define SERVO_JEPIT_KIRI 2
#define SERVO_JEPIT_KANAN 4
#define SERVO_ANGKAT_KIRI 5
#define SERVO_ANGKAT_KANAN 18

// === PIN ULTRASONIC ===
#define TRIG 19
#define ECHO 21

// === KONSTANTA PID ===
#define KP 0.8    // Proportional gain
#define KD 0.3    // Derivative gain
#define KI 0.01   // Integral gain

// === KECEPATAN MOTOR ===
#define BASE_SPEED 180
#define MAX_SPEED 255
#define MIN_SPEED 100

// === VARIABEL GLOBAL ===
extern int sensor[5];
extern long jarak;
extern bool membawaObjek;
extern int titikSekarang;

// === SERVO OBJECTS ===
extern Servo servoJepitKiri;
extern Servo servoJepitKanan;
extern Servo servoAngkatKiri;
extern Servo servoAngkatKanan;

#endif