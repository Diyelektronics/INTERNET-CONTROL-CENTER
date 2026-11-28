# INTERNET CONTROL CENTER
### ESP32 Single Router Edition

**Created by DIY Elektronics**

<img width="1280" height="720" alt="2026-11-28_10-53-19" src="https://github.com/user-attachments/assets/5c9bfb66-3340-4d4f-90ce-3d9b4c95c893" />

<!-- Upload your image to GitHub, then replace this comment with: -->
<!-- ![INTERNET CONTROL CENTER](images/internet-control-center.jpg) -->

---

## Project Overview

INTERNET CONTROL CENTER is an ESP32-based Wi-Fi and internet monitoring dashboard featuring an ILI9341 TFT display.

The project provides a simple, real-time view of your router connection and internet status.

## Features

- Wi-Fi connection monitoring
- Connected router name (SSID)
- Wi-Fi signal strength (RSSI)
- Internet connectivity monitoring
- HTTP response-time measurement
- Wi-Fi connection uptime
- Automatic Wi-Fi reconnection
- TFT color dashboard
- Serial Monitor status messages

## Hardware Requirements

- ESP32 Dev Module
- ILI9341 2.8-inch TFT display (240 × 320)
- 2.4 GHz Wi-Fi network

## Display Connections

| TFT Signal | ESP32 GPIO |
|---|---:|
| MISO | 12 |
| MOSI | 13 |
| SCLK | 14 |
| CS | 15 |
| DC | 2 |
| RESET | -1 |
| Backlight | 21 |
| Touch CS | 33 |

The display is configured for landscape orientation.

## Software Requirements

- Visual Studio Code
- PlatformIO IDE extension
- ESP32 Arduino framework
- TFT_eSPI library

## Installation

1. Download or clone this repository.
2. Open the project folder in Visual Studio Code.
3. Make sure PlatformIO is installed.
4. Open `src/main.cpp`.
5. Enter your Wi-Fi credentials in the Wi-Fi settings section.
6. Connect your ESP32 to your computer.
7. Build and upload the firmware using PlatformIO.

## Wi-Fi Configuration

Open `src/main.cpp` and locate:

```cpp
const char* routerSSID = "YOUR-WIFI-SSID";
const char* routerPassword = "YOUR-WIFI-PASSWORD";
```

Replace the placeholders with your own Wi-Fi network information.

**Important:** Never publish your personal Wi-Fi credentials in a public repository.

## Internet Monitoring

The firmware checks internet connectivity using Google's HTTP connectivity endpoint.

It measures the time taken to receive the HTTP response.

This is an HTTP response-time measurement, not a traditional ICMP ping.

## Project Information

| Detail | Information |
|---|---|
| Project | INTERNET CONTROL CENTER |
| Edition | Single Router |
| Platform | ESP32 |
| Display | ILI9341 TFT |
| Creator | DIY Elektronics |
| License | MIT |

## Credits

Designed and developed by **DIY Elektronics**.

Third-party libraries and frameworks retain their respective licenses and attributions.

## License

This project is released under the MIT License. See the `LICENSE` file for details.
