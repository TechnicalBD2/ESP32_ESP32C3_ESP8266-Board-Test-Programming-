
#include <WiFi.h>
#include <WebServer.h>

// ===============================
// ESP32 SYSTEM CHECK
// ===============================

const char* AP_SSID = "ESP32 WiFi";
const char* AP_PASSWORD = "12345678";

const int LED_PIN = 2;

WebServer server(80);

unsigned long previousMillis = 0;
const unsigned long blinkInterval = 500;

bool ledState = false;

// ===============================
// WEB DASHBOARD
// ===============================

String getDashboard() {

  String html = R"rawliteral(
<!DOCTYPE html>
<html>

<head>

<meta name="viewport" content="width=device-width, initial-scale=1">
<title>ESP32 System Status</title>

<style>

* {
  box-sizing: border-box;
}

body {
  margin: 0;
  background: #05080b;
  color: #00ff88;
  font-family: monospace;
  min-height: 100vh;
  display: flex;
  justify-content: center;
  align-items: center;
}

.container {
  width: 94%;
  max-width: 700px;
}

.header {
  border: 1px solid #00ff88;
  padding: 18px;
  text-align: center;
  box-shadow: 0 0 20px rgba(0,255,136,0.15);
  background: #07100d;
}

.title {
  font-size: 32px;
  font-weight: bold;
  letter-spacing: 3px;
}

.subtitle {
  margin-top: 8px;
  color: #78ffbd;
  font-size: 13px;
}

.status {
  margin-top: 18px;
  padding: 25px;
  border: 1px solid #00ff88;
  text-align: center;
  background: #06130d;
}

.ok {
  font-size: 34px;
  font-weight: bold;
  animation: pulse 1.5s infinite;
}

.noProblem {
  margin-top: 10px;
  font-size: 18px;
  color: #b5ffd8;
}

@keyframes pulse {
  0% {
    opacity: 1;
    text-shadow: 0 0 5px #00ff88;
  }

  50% {
    opacity: 0.55;
    text-shadow: 0 0 25px #00ff88;
  }

  100% {
    opacity: 1;
    text-shadow: 0 0 5px #00ff88;
  }
}

.grid {
  display: grid;
  grid-template-columns: 1fr 1fr;
  gap: 12px;
  margin-top: 15px;
}

.card {
  border: 1px solid #12663f;
  background: #07100d;
  padding: 18px;
}

.label {
  color: #6cae8d;
  font-size: 12px;
  margin-bottom: 8px;
}

.value {
  color: #00ff88;
  font-size: 18px;
  font-weight: bold;
}

.online {
  color: #00ff88;
}

.footer {
  text-align: center;
  margin-top: 15px;
  color: #477c62;
  font-size: 11px;
}

@media(max-width:500px) {
  .title {
    font-size: 25px;
  }

  .ok {
    font-size: 28px;
  }

  .grid {
    grid-template-columns: 1fr;
  }
}

</style>

<script>

function updateStatus() {

  fetch('/status')
    .then(response => response.json())
    .then(data => {

      document.getElementById("uptime").innerHTML =
        data.uptime;

      document.getElementById("clients").innerHTML =
        data.clients;

      document.getElementById("ip").innerHTML =
        data.ip;

      document.getElementById("led").innerHTML =
        data.led;

    });

}

setInterval(updateStatus, 1000);

</script>

</head>

<body>

<div class="container">

  <div class="header">

    <div class="title">
      ESP32 SYSTEM
    </div>

    <div class="subtitle">
      DEVICE MONITORING DASHBOARD
    </div>

  </div>

  <div class="status">

    <div class="ok">
      ESP32 ALL OK
    </div>

    <div class="noProblem">
      NO PROBLEM DETECTED
    </div>

  </div>

  <div class="grid">

    <div class="card">
      <div class="label">
        DEVICE STATUS
      </div>

      <div class="value online">
        ONLINE
      </div>
    </div>

    <div class="card">
      <div class="label">
        LED STATUS
      </div>

      <div class="value" id="led">
        BLINKING
      </div>
    </div>

    <div class="card">
      <div class="label">
        WIFI ACCESS POINT
      </div>

      <div class="value">
        RUNNING
      </div>
    </div>

    <div class="card">
      <div class="label">
        IP ADDRESS
      </div>

      <div class="value" id="ip">
        192.168.4.1
      </div>
    </div>

    <div class="card">
      <div class="label">
        CONNECTED DEVICES
      </div>

      <div class="value" id="clients">
        0
      </div>
    </div>

    <div class="card">
      <div class="label">
        SYSTEM UPTIME
      </div>

      <div class="value" id="uptime">
        0 sec
      </div>
    </div>

  </div>

  <div class="footer">
    ESP32 WiFi • SYSTEM CHECK • ALL SYSTEMS NORMAL
  </div>

</div>

</body>
</html>
)rawliteral";

  return html;
}

// ===============================
// STATUS API
// ===============================

void handleStatus() {

  unsigned long uptimeSeconds = millis() / 1000;

  unsigned long hours = uptimeSeconds / 3600;

  unsigned long minutes = (uptimeSeconds % 3600) / 60;

  unsigned long seconds = uptimeSeconds % 60;

  String uptime =
    String(hours) + "h " +
    String(minutes) + "m " +
    String(seconds) + "s";

  int clients = WiFi.softAPgetStationNum();

  String json = "{";

  json += "\"uptime\":\"" + uptime + "\",";
  json += "\"clients\":\"" + String(clients) + "\",";
  json += "\"ip\":\"" + WiFi.softAPIP().toString() + "\",";
  json += "\"led\":\"BLINKING\"";

  json += "}";

  server.send(200, "application/json", json);
}

// ===============================
// ROOT PAGE
// ===============================

void handleRoot() {

  server.send(
    200,
    "text/html",
    getDashboard()
  );

}

// ===============================
// NOT FOUND
// ===============================

void handleNotFound() {

  server.send(
    404,
    "text/plain",
    "ESP32: Page Not Found"
  );

}

// ===============================
// SETUP
// ===============================

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  digitalWrite(LED_PIN, LOW);

  // Start Access Point

  WiFi.mode(WIFI_AP);

  WiFi.softAP(
    AP_SSID,
    AP_PASSWORD
  );

  delay(500);

  Serial.println();
  Serial.println("==============================");
  Serial.println("ESP32 SYSTEM CHECK");
  Serial.println("==============================");

  Serial.print("WiFi SSID: ");
  Serial.println(AP_SSID);

  Serial.print("Password: ");
  Serial.println(AP_PASSWORD);

  Serial.print("IP Address: ");
  Serial.println(WiFi.softAPIP());

  Serial.println("==============================");

  // Web Server

  server.on("/", handleRoot);

  server.on("/status", handleStatus);

  server.onNotFound(handleNotFound);

  server.begin();

  Serial.println("Web Server Started");

}

// ===============================
// LOOP
// ===============================

void loop() {

  server.handleClient();

  // LED BLINK

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= blinkInterval) {

    previousMillis = currentMillis;

    ledState = !ledState;

    digitalWrite(LED_PIN, ledState);

  }

}
