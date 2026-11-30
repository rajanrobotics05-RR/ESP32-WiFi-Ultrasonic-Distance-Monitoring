📡 ESP32 Wi-Fi Ultrasonic Distance Monitoring System

Developed by Rajan Robotics
Vision to Reality

📌 Project Overview

The ESP32 Wi-Fi Ultrasonic Distance Monitoring System is an IoT-based project that measures the distance between the sensor and an object using an HC-SR04 ultrasonic sensor.

The ESP32 calculates the distance using the time taken by the ultrasonic pulse to travel to an object and return after reflection.

The measured distance is displayed in real time on a smartphone or computer through a web page hosted by the ESP32.

The ESP32 operates in Wi-Fi Access Point mode, so no external Wi-Fi router or internet connection is required.

🎯 Objectives

- Interface an HC-SR04 ultrasonic sensor with ESP32.
- Understand ultrasonic distance measurement.
- Calculate distance using echo pulse duration.
- Configure ESP32 in Wi-Fi Access Point mode.
- Develop a web-based distance monitoring dashboard.
- Display real-time sensor readings on a smartphone.

🧰 Components Required

S.No.| Component| Quantity
1| ESP32 DevKit V1| 1
2| HC-SR04 Ultrasonic Sensor| 1
3| 1KΩ Resistor| 1
4| 2KΩ Resistor| 1
5| Breadboard| 1
6| Jumper Wires| As required
7| USB Cable| 1

🔌 Circuit Connections

HC-SR04 – ESP32 DevKit V1

HC-SR04 Pin| ESP32 Connection
VCC| 5V
GND| GND
TRIG| GPIO 5
ECHO| GPIO 18 through voltage divider

ECHO Voltage Divider

The HC-SR04 ECHO pin produces approximately 5V, while ESP32 GPIO pins are designed for 3.3V logic.

Use a voltage divider with 1KΩ and 2KΩ resistors.

- HC-SR04 ECHO → 1KΩ resistor → GPIO 18
- GPIO 18 → 2KΩ resistor → GND

This reduces the ECHO voltage to approximately 3.3V.

⚙️ Working Principle

1. ESP32 sends a trigger pulse to the HC-SR04 sensor.
2. The sensor transmits ultrasonic waves.
3. The ultrasonic waves reflect from the detected object.
4. The sensor produces an ECHO pulse corresponding to the travel time.
5. ESP32 measures the ECHO pulse duration.
6. Distance is calculated using the speed of sound.
7. The ESP32 web server provides the latest distance reading.
8. A smartphone or computer displays the measurement through a browser.

Distance Calculation

Distance is calculated using:

Distance (cm) = (Echo Time × 0.0343) / 2

The division by 2 accounts for the outgoing and returning journey of the ultrasonic wave.

📡 Wi-Fi Configuration

Parameter| Value
Wi-Fi Mode| Access Point
SSID| Rajan_Robotics
Password| RR123456
IP Address| 192.168.4.1
Web Server Port| 80

✨ Features

- Real-time distance measurement.
- HC-SR04 ultrasonic sensor interfacing.
- Wi-Fi Access Point operation.
- Browser-based monitoring dashboard.
- Automatic periodic distance updates.
- No external Wi-Fi router required.
- No internet connection required.
- Beginner-friendly IoT project.

💻 Software Requirements

- Arduino IDE
- ESP32 Arduino Board Package
- WiFi.h
- WebServer.h
- Smartphone or computer with Wi-Fi and web browser

WiFi.h and WebServer.h are included with the ESP32 Arduino board package. No additional Arduino library is required.

🧪 Testing Procedure

1. Connect the HC-SR04 sensor to ESP32.
2. Connect the ECHO pin through the voltage divider.
3. Upload the Arduino program.
4. Open Serial Monitor at 115200 baud.
5. Connect your smartphone to Rajan_Robotics.
6. Open http://192.168.4.1 in a browser.
7. Place an object in front of the ultrasonic sensor.
8. Observe the distance updating on the web page.

🏠 Applications

- Smart parking assistance.
- Obstacle detection.
- Object distance monitoring.
- Robotics navigation demonstrations.
- Water tank level monitoring prototypes.
- IoT sensor monitoring.

🚀 Future Improvements

- Add an OLED display.
- Add a buzzer for distance alerts.
- Add multiple distance thresholds.
- Develop an ultrasonic parking assistance system.
- Store readings in an IoT cloud platform.
- Add graphical distance history.
- Integrate with an ESP32-based robotic system.

⚠️ Safety Notes

- Never connect the HC-SR04 ECHO output directly to an ESP32 GPIO.
- Always use the specified voltage divider or a suitable 3.3V logic-level converter.
- Keep the sensor connections secure.
- Ultrasonic readings can be affected by soft, angled or irregular surfaces.

📁 Repository Structure

ESP32-WiFi-Ultrasonic-Distance-Monitoring/
│
├── Code/
│   └── ESP32_WiFi_Ultrasonic_Distance.ino
│
├── Circuit/
│   └── circuit_diagram.png
│
├── Images/
│   └── working_prototype.jpg
│
├── Videos/
│   └── demo_video_link.txt
│
├── README.md
└── LICENSE

👨‍💻 Developed By

Rajan Robotics
Vision to Reality

Government Recognised Enterprise
UDYAM Registration: UDYAM-TN-27-0023934

Learn | Build | Innovate | Inspire


![ESP32 Wi-Fi Ultrasonic Distance Monitoring](ESP32_WiFi_Ultrasonic_Distance_Monitoring.png)
---

⭐ If you find this project useful, consider starring this repository!
