#pragma once

// WiFi Credentials
constexpr char kWifiSsid[] = "ye";
constexpr char kWifiPass[] = "AAAAAAAA";

// Camera Pins (ESP32-CAM AI-Thinker)
namespace CameraPins {
constexpr int PWDN = 32;
constexpr int RESET = -1;
constexpr int XCLK = 0;
constexpr int SIOD = 26;
constexpr int SIOC = 27;
constexpr int Y9 = 35;
constexpr int Y8 = 34;
constexpr int Y7 = 39;
constexpr int Y6 = 36;
constexpr int Y5 = 21;
constexpr int Y4 = 19;
constexpr int Y3 = 18;
constexpr int Y2 = 5;
constexpr int VSYNC = 25;
constexpr int HREF = 23;
constexpr int PCLK = 22;
}  // namespace CameraPins
