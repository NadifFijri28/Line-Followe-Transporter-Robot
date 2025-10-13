// transporter.ino
#ifndef TRANSPORTER_INO
#define TRANSPORTER_INO

#include <Arduino.h>
#include "config.ino"

// Forward declarations
void berhenti();
void gripperAmbil();
void gripperLepas();

long bacaJarak() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  
  long durasi = pulseIn(ECHO, HIGH, 20000); // Reduced timeout to 20ms for faster response
  if (durasi == 0) {
    return 200;
  }
  return durasi * 0.034 / 2;
}

void ambilObjek() {
  berhenti();
  delay(200); // Reduced delay
  gripperAmbil();
  membawaObjek = true;
  delay(300); // Reduced delay
}

void lepasObjek() {
  berhenti();
  delay(200); // Reduced delay
  gripperLepas();
  membawaObjek = false;
  delay(300); // Reduced delay
}

// Fast object detection for better response
bool deteksiObjekCepat() {
  jarak = bacaJarak();
  return (jarak < 8 && jarak > 2);
}

#endif