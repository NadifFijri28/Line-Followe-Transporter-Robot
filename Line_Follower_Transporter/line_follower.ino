// line_follower.ino
#ifndef LINE_FOLLOWER_INO
#define LINE_FOLLOWER_INO

#include <Arduino.h>

unsigned long lineLostTime = 0;
bool lineLost = false;

// DEKLARASI FUNGSI DITAMBAHKAN
int readLineSensors();
void followLine();
bool isLineLost();
void findLine();

void initLineFollower() {
  lineLostTime = 0;
  lineLost = false;
  Serial.println("✅ Line Follower Initialized");
}

int readLineSensors() {
  int sensorValues[5];
  int sum = 0;
  int weightedSum = 0;
  
  // Baca semua sensor
  for (int i = 0; i < 5; i++) {
    sensorValues[i] = digitalRead(irSensorPins[i]);
    sum += sensorValues[i];
    weightedSum += sensorValues[i] * (i - 2); // -2, -1, 0, 1, 2
  }
  
  // Jika tidak ada garis terdeteksi
  if (sum == 0) {
    return -100; // Nilai error khusus
  }
  
  return weightedSum * 100 / sum; // Normalisasi ke range -200 sampai +200
}

void followLine() {
  int error = readLineSensors();
  
  // Jika garis hilang
  if (error == -100) {
    if (!lineLost) {
      lineLostTime = millis();
      lineLost = true;
    }
    
    // Jika garis hilang lebih dari threshold, cari garis
    if (millis() - lineLostTime > lineLostThreshold) {
      findLine();
    } else {
      motorDriver.stop(); // Berhenti sebentar
    }
    return;
  }
  
  lineLost = false;
  
  // PID Control
  int motorAdjust = KP * error + KD * (error - lastError);
  lastError = error;
  
  int leftSpeed = motorSpeed - motorAdjust;
  int rightSpeed = motorSpeed + motorAdjust;
  
  // Batasi speed antara 0-255
  leftSpeed = constrain(leftSpeed, 0, 255);
  rightSpeed = constrain(rightSpeed, 0, 255);
  
  motorDriver.smoothTurn(leftSpeed, rightSpeed);
}

bool isLineLost() {
  return lineLost;
}

void findLine() {
  Serial.println("🔍 Searching for line...");
  
  // Putar kanan-kiri untuk mencari garis
  motorDriver.turnRight(150);
  delay(300);
  
  for (int i = 0; i < 5; i++) {
    if (readLineSensors() != -100) {
      Serial.println("✅ Line found!");
      return;
    }
    motorDriver.turnLeft(150);
    delay(300);
    motorDriver.turnRight(150);
    delay(300);
  }
  
  // Jika tidak ketemu, stop
  motorDriver.stop();
  Serial.println("❌ Line not found!");
}

#endif