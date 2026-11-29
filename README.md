ESP WiFi System Monitoring Dashboard

A WiFi-based system monitoring project for ESP32, ESP32-C3, and ESP8266 development boards.

This project creates a local WiFi Access Point and a responsive web dashboard to monitor basic device information in real time.

Supported Boards

- ESP32
- ESP32-C3
- ESP8266

Features

- WiFi Access Point mode
- Responsive web-based dashboard
- Real-time device status monitoring
- Connected WiFi client counter
- Local IP address display
- System uptime monitoring
- Built-in LED blinking
- Automatic dashboard status updates
- Dark-themed monitoring interface
- Mobile-friendly dashboard

Project Structure

ESP-WiFi-System-Monitoring/
│
├── ESP32/
│   └── ESP32_System_Monitoring.ino
│
├── ESP32-C3/
│   └── ESP32_C3_System_Monitoring.ino
│
├── ESP8266/
│   └── ESP8266_System_Monitoring.ino
│
└── README.md

Hardware Requirements

- ESP32 Development Board
- ESP32-C3 Development Board
- ESP8266 Development Board
- USB Data Cable
- Smartphone or Computer

Default WiFi Credentials

Setting| Value
WiFi Mode| Access Point
Password| 12345678
Default IP| 192.168.4.1
Web Server Port| 80

The WiFi network name depends on the selected board.

Board Configuration

Board| WiFi SSID| LED Pin
ESP32| ESP32 WiFi| GPIO 2
ESP32-C3| ESP32 C3 WiFi| GPIO 8
ESP8266| ESP8266 WiFi| LED_BUILTIN

Note: LED pins and built-in LED polarity may vary depending on the development board.

Required Libraries

ESP32 / ESP32-C3

- WiFi.h
- WebServer.h

These libraries are included with the ESP32 Arduino Core.

ESP8266

- ESP8266WiFi.h
- ESP8266WebServer.h

These libraries are included with the ESP8266 Arduino Core.

How to Use

1. Download or clone this repository.
2. Open the folder for your development board.
3. Open the corresponding ".ino" file in Arduino IDE or a compatible environment.
4. Select the correct development board.
5. Upload the code.
6. Connect your smartphone or computer to the ESP WiFi network.
7. Open a web browser.
8. Visit "http://192.168.4.1".

Dashboard Information

The dashboard displays:

- Device Status
- LED Status
- WiFi Access Point
- IP Address
- Connected Devices
- System Uptime

Technology Used

- Arduino C++
- HTML5
- CSS3
- JavaScript
- ESP WiFi Access Point
- HTTP Web Server
- JSON API

Applications

- ESP board testing
- WiFi connectivity testing
- Embedded system monitoring
- DIY electronics projects
- IoT learning and experimentation
- Local network monitoring

Developer

Technical BD

DIY Electronics | ESP32 | ESP8266 | ESP32-C3 | IoT | Robotics

YouTube: Technical BD

License

This project is available under the MIT License.

---

If you find this project useful, consider giving this repository a ⭐ on GitHub.
