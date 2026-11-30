
/*
  ESP32 Wi-Fi Ultrasonic Distance Monitoring System

  Board  : ESP32 DevKit V1
  Sensor : HC-SR04 Ultrasonic Sensor

  TRIG   : GPIO 5
  ECHO   : GPIO 18 (through voltage divider)

  Developed by: Rajan Robotics
  Vision to Reality
*/

#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Access Point
const char* ssid = "Rajan_Robotics";
const char* password = "RR123456";

// Sensor pins
#define TRIG_PIN 5
#define ECHO_PIN 18

// Web server
WebServer server(80);

// Measure distance
float getDistance() {

  // Clear trigger
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send 10 microsecond trigger pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo pulse (30 ms timeout)
  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000UL);

  if (duration == 0) {
    return -1;
  }

  // Calculate distance in centimetres
  float distance = duration * 0.0343 / 2.0;

  return distance;
}

// Main web page
const char webpage[] PROGMEM = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport"
content="width=device-width, initial-scale=1">

<title>Rajan Robotics</title>

<style>
body {
  font-family: Arial;
  text-align: center;
  background: #eef2f7;
  padding: 20px;
}

.container {
  background: white;
  max-width: 400px;
  margin: auto;
  padding: 25px;
  border-radius: 15px;
  box-shadow: 0 3px 12px #aaa;
}

h1 {
  color: #d71920;
}

.distance {
  font-size: 48px;
  color: #174ea6;
  font-weight: bold;
  margin: 25px;
}

.status {
  font-size: 18px;
  color: #444;
}

.footer {
  margin-top: 25px;
  color: #777;
}
</style>
</head>

<body>

<div class="container">

<h1>RAJAN ROBOTICS</h1>

<h2>Ultrasonic Distance Monitor</h2>

<p>Measured Distance</p>

<div class="distance">
<span id="distance">--</span>
</div>

<p class="status" id="status">
Waiting for sensor...
</p>

<p>Unit: centimetres (cm)</p>

<div class="footer">
Vision to Reality
</div>

</div>

<script>

function updateDistance() {

  fetch('/distance')
  .then(response => response.text())
  .then(value => {

    if (value === "ERROR") {

      document.getElementById("distance").innerHTML = "--";

      document.getElementById("status").innerHTML =
        "No Echo Detected";

    } else {

      document.getElementById("distance").innerHTML =
        value;

      document.getElementById("status").innerHTML =
        "Sensor Working";

    }

  })
  .catch(error => {

    document.getElementById("status").innerHTML =
      "Connection Error";

  });
}

// Update every 500 milliseconds
setInterval(updateDistance, 500);

updateDistance();

</script>

</body>
</html>
)rawliteral";

// Handle dashboard
void handleRoot() {

  server.send(200, "text/html", webpage);

}

// Handle distance request
void handleDistance() {

  float distance = getDistance();

  if (distance < 0) {

    server.send(200, "text/plain", "ERROR");

  } else {

    server.send(
      200,
      "text/plain",
      String(distance, 1)
    );

    Serial.print("Distance: ");
    Serial.print(distance, 1);
    Serial.println(" cm");

  }
}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  digitalWrite(TRIG_PIN, LOW);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32 Ultrasonic Distance Monitor");
  Serial.println("--------------------------------");

  // Start Wi-Fi Access Point
  WiFi.softAP(ssid, password);

  Serial.print("Wi-Fi Name: ");
  Serial.println(ssid);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  // Configure web server
  server.on("/", handleRoot);
  server.on("/distance", handleDistance);

  server.begin();

  Serial.println("Web Server Started!");
  Serial.println("Open http://192.168.4.1");
}

void loop() {

  server.handleClient();

}
