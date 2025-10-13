// Line_Follower_Transporter.ino
#include "config.ino"
#include "motor_driver.ino"
#include "gripper.ino"
#include "line_follower.ino"
#include "transporter.ino"

// Global variable definitions
int sensor[5] = {0};
long jarak = 0;
bool membawaObjek = false;
int titikSekarang = 0;

// PID variables definitions (hanya di file utama)
float error = 0;
float lastError = 0;
float integral = 0;
float derivative = 0;
int pidValue = 0;

void setup() {
  Serial.begin(115200);
  
  initMotor();
  initGripper();
  initLineFollower();
  
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  
  Serial.println("Line Follower Transporter Started");
  Serial.println("System initialized successfully");
  Serial.println("PID Controller: ON");
  Serial.println("Base Speed: " + String(BASE_SPEED));
}

void loop() {
  ikutiGaris();
  jarak = bacaJarak();

  // Debug information
  Serial.print("Error: ");
  Serial.print(error);
  Serial.print(" | PID: ");
  Serial.print(pidValue);
  Serial.print(" | Jarak: ");
  Serial.print(jarak);
  Serial.print(" cm | Membawa objek: ");
  Serial.print(membawaObjek);
  Serial.print(" | Titik: ");
  Serial.println(titikSekarang);

  // Jika mendeteksi objek di depan dan tidak membawa objek
  if (jarak < 8 && jarak > 2 && !membawaObjek) {
    berhenti();
    delay(100);
    ambilObjek();
    titikSekarang++;
    Serial.print("Objek diambil. Titik sekarang: ");
    Serial.println(titikSekarang);
    
    // Continue immediately after picking up
    delay(300);
  }

  // Jika mendeteksi simpang (area drop) dan membawa objek
  if (deteksiSimpang() && membawaObjek) {
    berhenti();
    delay(100);
    lepasObjek();
    Serial.println("Objek dilepas di area drop");
    
    // Continue immediately after dropping
    delay(300);
  }

  // Optimized finish condition
  if (titikSekarang >= 4 && !membawaObjek) {
    berhenti();
    Serial.println("Misi selesai! Semua objek telah diangkut.");
    Serial.println("Performance: Track completed successfully");
    
    // Blink LED or other indication instead of infinite loop
    for(int i = 0; i < 5; i++) {
      Serial.println("*** FINISHED ***");
      delay(1000);
    }
    
    while (true) {
      delay(1000);
    }
  }

  delay(10); // Reduced delay for faster response
}