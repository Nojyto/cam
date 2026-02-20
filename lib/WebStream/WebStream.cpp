#include "WebStream.h"

#include <Arduino.h>

#include "../../include/AppConfig.h"

namespace {
constexpr char kPartBoundary[] = "123456789000000000000987654321";
const char* kStreamContentType =
    "multipart/x-mixed-replace;boundary="
    "123456789000000000000987654321";
const char* kStreamBoundary =
    "\r\n--"
    "123456789000000000000987654321"
    "\r\n";
const char* kStreamPart =
    "Content-Type: image/jpeg\r\n"
    "Content-Length: %u\r\n"
    "X-Accel-XY: %d,%d\r\n"
    "X-Flow-XY: %d,%d\r\n\r\n";
}  // namespace

bool WebStream::initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = CameraPins::Y2;
  config.pin_d1 = CameraPins::Y3;
  config.pin_d2 = CameraPins::Y4;
  config.pin_d3 = CameraPins::Y5;
  config.pin_d4 = CameraPins::Y6;
  config.pin_d5 = CameraPins::Y7;
  config.pin_d6 = CameraPins::Y8;
  config.pin_d7 = CameraPins::Y9;
  config.pin_xclk = CameraPins::XCLK;
  config.pin_pclk = CameraPins::PCLK;
  config.pin_vsync = CameraPins::VSYNC;
  config.pin_href = CameraPins::HREF;
  config.pin_sccb_sda = CameraPins::SIOD;
  config.pin_sccb_scl = CameraPins::SIOC;
  config.pin_pwdn = CameraPins::PWDN;
  config.pin_reset = CameraPins::RESET;
  config.xclk_freq_hz = 8000000;
  config.pixel_format = PIXFORMAT_JPEG;

  if (psramFound()) {
    config.frame_size = FRAMESIZE_VGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_CIF;
    config.jpeg_quality = 12;
    config.fb_count = 1;
  }

  return (esp_camera_init(&config) == ESP_OK);
}

esp_err_t WebStream::streamHandler(httpd_req_t* req) {
  TelemetryData* sensorData = (TelemetryData*)req->user_ctx;
  camera_fb_t* fb = nullptr;
  esp_err_t res = ESP_OK;
  char part_buf[128];
  res = httpd_resp_set_type(req, kStreamContentType);
  if (res != ESP_OK) return res;
  while (true) {
    fb = esp_camera_fb_get();
    if (fb == nullptr) {
      res = ESP_FAIL;
    } else {
        size_t hlen = snprintf(part_buf, 128, kStreamPart,
                               fb->len,
                               sensorData->ax, sensorData->ay,
                               sensorData->flowX, sensorData->flowY);
        res = httpd_resp_send_chunk(req, part_buf, static_cast<ssize_t>(hlen));
        if (res == ESP_OK) res = httpd_resp_send_chunk(req, (const char*)fb->buf, static_cast<ssize_t>(fb->len));
        if (res == ESP_OK) res = httpd_resp_send_chunk(req, kStreamBoundary, strlen(kStreamBoundary));
    }
    if (fb) esp_camera_fb_return(fb);
    if (res != ESP_OK) break;
  }
  return res;
}

void WebStream::startServer(TelemetryData* dataPtr) {
  httpd_config_t config = HTTPD_DEFAULT_CONFIG();
  config.server_port = 80;
  httpd_uri_t stream_uri = {
    .uri = "/",
    .method = HTTP_GET,
    .handler = streamHandler,
    .user_ctx = dataPtr
  };
  if (httpd_start(&httpd, &config) == ESP_OK) {
    httpd_register_uri_handler(httpd, &stream_uri);
  }
}
