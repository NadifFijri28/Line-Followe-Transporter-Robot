// Line_Follower_Transporter.ino
#include "config.ino"
#include "motor_driver.ino"
#include "gripper.ino"
#include "line_follower.ino"
#include "transporter.ino"

// DEKLARASI FUNGSI GLOBAL DITAMBAHKAN
void initGripper();
void initLineFollower();
void initTransporter();
void updateTransporter();

void setup() {
  Serial.begin(115200);
  Serial.println("🤖 Line Follower Transporter Starting...");
  
  initConfig();
  motorDriver.init();
  initGripper();        // Diubah dari gripper.init()
  initLineFollower();   // Diubah dari lineFollower.init()
  initTransporter();    // Diubah dari transporter.init()
  
  Serial.println("🎉 System Ready! Starting operation...");
  delay(2000);
}

void loop() {
  updateTransporter();  // Diubah dari transporter.update()
  delay(50);
}