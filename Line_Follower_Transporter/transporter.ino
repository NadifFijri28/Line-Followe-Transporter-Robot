// transporter.ino
#ifndef TRANSPORTER_INO
#define TRANSPORTER_INO

#include <Arduino.h>

enum State { FOLLOWING, APPROACHING, GRIPPING, LIFTING, TRANSPORTING, DROPPING };
State currentState = FOLLOWING;
unsigned long stateStartTime = 0;
int transportDistance = 0;

// DEKLARASI FUNGSI DITAMBAHKAN
void initTransporter();
void updateTransporter();
long measureDistance();

void initTransporter() {
  currentState = FOLLOWING;
  stateStartTime = millis();
  transportDistance = 0;
  Serial.println("✅ Transporter System Initialized");
}

long measureDistance() {
  digitalWrite(ultrasonicTrigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(ultrasonicTrigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(ultrasonicTrigPin, LOW);
  
  long duration = pulseIn(ultrasonicEchoPin, HIGH, 30000);
  
  if (duration == 0) {
    return -1; // Error
  }
  
  return duration * 0.034 / 2;
}

void updateTransporter() {
  long distance = measureDistance();
  
  switch (currentState) {
    case FOLLOWING:
      followLine();
      
      if (distance > 0 && distance <= objectDistanceThreshold && !isObjectGripped()) {
        currentState = APPROACHING;
        stateStartTime = millis();
        Serial.println("🎯 Object detected - Approaching");
      }
      break;
      
    case APPROACHING:
      motorDriver.moveForward(100);
      
      if (distance <= 5) {
        currentState = GRIPPING;
        stateStartTime = millis();
        motorDriver.stop();
        Serial.println("🤖 Gripping object");
      }
      
      if (millis() - stateStartTime > 5000) { // Timeout 5 detik
        currentState = FOLLOWING;
        Serial.println("⏰ Approach timeout");
      }
      break;
      
    case GRIPPING:
      closeGripper();
      delay(1000);
      currentState = LIFTING;
      Serial.println("⬆️ Lifting object");
      break;
      
    case LIFTING:
      liftGripper();
      delay(1000);
      currentState = TRANSPORTING;
      transportDistance = 0;
      Serial.println("🚚 Transporting object");
      break;
      
    case TRANSPORTING:
      followLine();
      transportDistance++;
      
      // Transport selama 10 detik atau sampai garis hilang
      if (transportDistance > 100 || isLineLost()) {
        currentState = DROPPING;
        motorDriver.stop();
        Serial.println("📦 Dropping object");
      }
      break;
      
    case DROPPING:
      lowerGripper();
      delay(1000);
      openGripper();
      delay(1000);
      liftGripper(); // Kembali ke posisi transport
      
      currentState = FOLLOWING;
      Serial.println("✅ Object delivered - Resuming line following");
      break;
  }
}

#endif