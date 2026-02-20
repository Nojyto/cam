# ESP32-CAM High-Performance MJPEG Streamer

A high-performance video streaming server for the ESP32-CAM (AI Thinker) board using the Arduino framework on PlatformIO. Optimized for stability and smooth framerates.

## Project Structure

This project is modular (PlatformIO Standard):

- `src/main.cpp`: Entry point. Initializes modules and starts the loop.
- `include/AppConfig.h`: Contains WiFi credentials and Pin Definitions.
- `lib/WebStream/`: Contains the camera driver and HTTP server logic (reusable module).

## Setup & Installation

1. **Install Drivers:** Ensure CH340 drivers are installed for the programmer shield.
2. **Configure WiFi:**
   - Open `include/AppConfig.h`
   - Update `kWifiSsid` and `kWifiPass`.
3. **Upload:**
   - Connect board via USB.
   - Click the **PlatformIO Upload (→)** button.
   - _Note:_ If using the MB shield, no buttons need to be pressed. If using FTDI, bridge IO0 to GND.

## Antenna Configuration

The ESP32-CAM has a hardware resistor that selects the antenna.

- **Internal Antenna (Default):** Resistor connects to the on-board squiggly line.
- **External Antenna:** You must **move the 0-ohm resistor** (next to the IPEX connector) to the position pointing _towards_ the connector.
GY-6500 Pin,ESP32-CAM Pin,Diagram Label (Reference)
VCC,3.3V,3.3v (Top Right)
GND,GND,GND
SCL,GPIO 15,RTC GPIO15 / HSPI_CS0
SDA,GPIO 13,RTC GPIO13 / HSPI_ID

PMW3901 Pin,ESP32-CAM Pin,Diagram Label (Reference)
VCC,3.3V,Shared with GY-6500
GND,GND,Shared with GY-6500
MISO,GPIO 2,RTC GPIO12 / HSPI_WP0
MOSI,GPIO 12,GPIO12 (Top Left)
SCK,GPIO 14,RTC GPIO14 / HSPI_CLK
CS,GPIO 0,GPIO0 / CLK1 (Middle Right)
