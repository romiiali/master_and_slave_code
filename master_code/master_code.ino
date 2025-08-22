#include <SPI.h>
#include <nRF24L01.h>
#include <RF24.h>
#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;
RF24 radio(A1, A0); // CE, CSN
const byte address[6] = "00001";
char angle;

void setup() {
  Serial.begin(9600);
  Wire.begin();
  
  // Initialize MPU6050 with proper parameters
  mpu.initialize();
  
  // Verify connection
  Serial.println("Testing device connections...");
  Serial.println(mpu.testConnection() ? "MPU6050 connection successful" : "MPU6050 connection failed");
  
  radio.begin();
  radio.openWritingPipe(address);
  radio.setPALevel(RF24_PA_MIN);
  radio.stopListening();
}

void loop() {
  // Read raw accelerometer measurements
  int16_t ax, ay, az;
  mpu.getAcceleration(&ax, &ay, &az);
  
  // Convert to g-force (divide by sensitivity factor for ±2g range: 16384)
  float accelX = ax / 16384.0;
  float accelY = ay / 16384.0;
  float accelZ = az / 16384.0;
  
  // Calculate pitch and roll
  int pitch = -(atan2(accelX, sqrt(accelY * accelY + accelZ * accelZ)) * 180.0) / M_PI;
  int roll = (atan2(accelY, accelZ) * 180.0) / M_PI;
  
  // Determine orientation
  if (pitch > 20) {
    angle = 'F';
    Serial.println("Forward");
  }
  else if (pitch < -20) {
    angle = 'B';
    Serial.println("Backward");
  }
  else if (roll > 20) {
    angle = 'R';
    Serial.println("Right");
  }
  else if (roll < -20) {
    angle = 'L';
    Serial.println("Left");
  }
  else {
    angle = 'S';
    Serial.println("Stable");
  }
  
  // Send data via radio
  bool sent = radio.write(&angle, sizeof(angle));
  
  // Small delay to stabilize
  delay(100);
}