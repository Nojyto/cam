#include <Arduino.h>
#include <Wire.h>
#include <SPI.h>
#include "Bitcraze_PMW3901.h"
#include "MPU6050.h"

// PMW3901 on D8 (CS Pin)
Bitcraze_PMW3901 flow(D8);
// MPU on I2C
MPU6050 accelgyro;

int16_t ax, ay, az, gx, gy, gz;

void setup() {
  Serial.begin(115200);

  // Initialize I2C for MPU
  Wire.begin(D2, D1);

  // Initialize SPI for PMW3901
  if (!flow.begin()) {
    Serial.println("Initialization of the flow sensor failed");
  } else {
    Serial.println("Flow sensor initialized.");
  }

  // Initialize MPU
  accelgyro.initialize();
  if (accelgyro.testConnection()) {
    Serial.println("MPU6050/6500 connection successful");
  } else {
    Serial.println("MPU6050/6500 connection failed");
  }
}

void loop() {
  // 1. Read Flow Sensor (Optical Flow)
  int16_t deltaX, deltaY;
  flow.readMotionCount(&deltaX, &deltaY);

  // 2. Read IMU (Accel/Gyro)
  accelgyro.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Print Combined Data
  Serial.print("FLOW X/Y: ");
  Serial.print(deltaX); Serial.print(" / ");
  Serial.print(deltaY);

  Serial.print("  |  ACCEL Z: ");
  Serial.println(az);

  delay(100);
}
