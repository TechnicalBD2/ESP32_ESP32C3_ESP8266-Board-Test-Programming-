
#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// ===============================
// ESP8266 SYSTEM CHECK
// ===============================

const char* AP_SSID = "ESP8266 WiFi";
const char* AP_PASSWORD = "12345678";

const int LED_PIN = LED_BUILTIN;

ESP8266WebServer server(80);

unsigned long previousMillis = 0;
const unsigned long blinkInterval = 500;

bool ledState = false;

// ===============================
// WEB DASHBOARD
// ===============================

String getDashboard() {

  return R"rawliteral(
<!DOCTYPE html>
<html>

<head>

<meta name="viewport" content="width=device-width,initial-scale=1">
<title>ESP8266 System</title>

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

.header, .status, .card {
  border: 1px solid #00ff88;
  background: #07100d;
  box-shadow: 0 0 18px rgba(0,255,136,.12);
}

.header {
  text-align: center;
  padding: 20px;
}

.title {
  font-size: 30px;
  font-weight: bold;
  letter-spacing: 3px;
}

.subtitle {
  margin-top: 8px;
  color: #78ffbd;
  font-size: 13px;
}

.status {
  text-align: center;
  padding: 28px;
  margin-top: 16px;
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
    opacity: .55;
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
  padding: 18px;
  border-color: #12663f;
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
    .then(r => r.json())
    .then(d => {

      document.getElementById("uptime").innerHTML =
        d.uptime;

      document.getElementById("clients").innerHTML =
        d.clients;

      document.getElementById("ip").innerHTML =
        d.ip;

      document.getElementById("led").innerHTML =
        d.led;

    });

}

setInterval(updateStatus, 1000);

</script>

</head>

<body>

<div class="container">

  <div class="header">

    <div class="title">
      ESP8266 SYSTEM
    </div>

    <div class="subtitle">
      DEVICE MONITORING DASHBOARD
    </div>

  </div>

  <div class="status">

    <div class="ok">
      ESP8266 ALL OK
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

      <div class="value">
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
        ESP8266 WiFi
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
        0s
      </div>
    </div>

  </div>

  <div class="footer">
    ESP8266 WiFi • SYSTEM CHECK • ALL SYSTEMS NORMAL
  </div>

</div>

</body>
</html>
)rawliteral";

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
// STATUS API
// ===============================

void handleStatus() {

  unsigned long total = millis() / 1000;

  unsigned long hours = total / 3600;

  unsigned long minutes = (total % 3600) / 60;

  unsigned long seconds = total % 60;

  String uptime =
    String(hours) + "h " +
    String(minutes) + "m " +
    String(seconds) + "s";

  String json = "{";

  json += "\"uptime\":\"" + uptime + "\",";
  json += "\"clients\":\"" + String(WiFi.softAPgetStationNum()) + "\",";
  json += "\"ip\":\"" + WiFi.softAPIP().toString() + "\",";
  json += "\"led\":\"BLINKING\"";

  json += "}";

  server.send(200, "application/json", json);

}

// ===============================
// SETUP
// ===============================

void setup() {

  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);

  // ESP8266 built-in LED সাধারণত active LOW

  digitalWrite(LED_PIN, HIGH);

  WiFi.mode(WIFI_AP);

  WiFi.softAP(
    AP_SSID,
    AP_PASSWORD
  );

  server.on("/", handleRoot);

  server.on("/status", handleStatus);

  server.begin();

  Serial.println("ESP8266 SYSTEM READY");

  Serial.print("SSID: ");
  Serial.println(AP_SSID);

  Serial.print("IP: ");
  Serial.println(WiFi.softAPIP());

}

// ===============================
// LOOP
// ===============================

void loop() {

  server.handleClient();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= blinkInterval) {

    previousMillis = currentMillis;

    ledState = !ledState;

    // Active LOW LED

    digitalWrite(LED_PIN, ledState ? LOW : HIGH);

  }

}
