#pragma once
#include "esp_camera.h"
#include "esp_http_server.h"

class WebStream {
 public:
  static bool initCamera();
  void startServer();

 private:
  static esp_err_t streamHandler(httpd_req_t* req);
  httpd_handle_t httpd = nullptr;
};
