#include <Arduino.h>
#include <WiFi.h>
#include <Wire.h>
#include <SPI.h>
#include <MPU6050.h>
#include "Bitcraze_PMW3901.h"
#include "AppConfig.h"
#include "WebStream.h"

#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

#define I2C_SDA 13
#define I2C_SCL 15
#define SCK_PIN  14
#define MISO_PIN 2
#define MOSI_PIN 12
#define CS_PIN   16

WebStream camera;
MPU6050 mpu;
Bitcraze_PMW3901 flow(CS_PIN);
TelemetryData currentTelemetry = {0, 0, 0, 0, 0};

void setup() {
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0);

  Serial.begin(115200);

  Wire.begin(I2C_SDA, I2C_SCL);
  mpu.initialize();
  if (mpu.testConnection()) {
    Serial.println("GY-6500: OK");
  }

  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CS_PIN);
  if (flow.begin()) {
    Serial.println("PMW3901: OK");
  } else {
    Serial.println("PMW3901: FAILED - check wiring to GPIO 16");
  }

  if (!WebStream::initCamera()) {
    Serial.println("Camera Failed");
  }

  WiFi.begin(kWifiSsid, kWifiPass);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  camera.startServer(&currentTelemetry);
  Serial.println("Stream and Telemetry Online");
}

void loop() {
  int16_t gx, gy, gz;
  mpu.getMotion6(&currentTelemetry.ax, &currentTelemetry.ay, &currentTelemetry.az, &gx, &gy, &gz);
  flow.readMotionCount(&currentTelemetry.flowX, &currentTelemetry.flowY);
  delay(50);
}
