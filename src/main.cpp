#include <Arduino.h>
#include <WiFi.h>

#include "AppConfig.h"
#include "WebStream.h"

WebStream camera;

void setup()
{
  Serial.begin(115200);

  if (!WebStream::initCamera())
  {
    Serial.println("Camera Init Failed");
    while (true)
    {
      delay(100);
    }
  }

  WiFiClass::mode(WIFI_STA);

  WiFi.setSleep(false);
  WiFi.begin(kWifiSsid, kWifiPass);

  while (WiFiClass::status() != WL_CONNECTED)
  {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected");
  Serial.print("Stream Ready: http://");
  Serial.println(WiFi.localIP());

  camera.startServer();
}

void loop()
{
  delay(10000);
}
