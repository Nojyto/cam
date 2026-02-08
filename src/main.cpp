#include <Arduino.h>

#define FLASH_LED_PIN 4

void setup() {
  // Start Serial Monitor
  Serial.begin(115200);
  Serial.println("ESP32-CAM is alive!");

  // Setup Flash LED
  pinMode(FLASH_LED_PIN, OUTPUT);
}

void loop() {
  Serial.println("Flash ON");
  digitalWrite(FLASH_LED_PIN, HIGH);
  delay(100);

  Serial.println("Flash OFF");
  digitalWrite(FLASH_LED_PIN, LOW);
  delay(2000);
}
