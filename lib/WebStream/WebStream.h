#pragma once
#include "esp_camera.h"
#include "esp_http_server.h"

struct TelemetryData {
  int16_t ax, ay, az;
  int16_t flowX, flowY;
};

class WebStream {
 public:
  static bool initCamera();
  void startServer(TelemetryData* dataPtr);

 private:
  static esp_err_t streamHandler(httpd_req_t* req);
  httpd_handle_t httpd = nullptr;
};
