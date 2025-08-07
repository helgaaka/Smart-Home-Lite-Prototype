#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"
#include <WiFiManager.h>

const char* ssid = "Tes";
const char* password = "12345678";

#define DHTPIN 14
#define DHTTYPE DHT11
#define RELAY_PIN1 26
#define RELAY_PIN2 27

DHT dht(DHTPIN, DHTTYPE);
WebServer server(80);

bool relayState = false;

// HTML Web Page
const char MAIN_page[] PROGMEM = R"=====( 
<!DOCTYPE html>
<html lang="id">
<head>
  <meta charset="UTF-8">
  <meta name="viewport" content="width=device-width, initial-scale=1.0">
  <title>Smart Home Lite</title>
  <style>
    body {
      margin: 0;
      font-family: 'Segoe UI', sans-serif;
      background: linear-gradient(to right, #e3f2fd, #e1f5fe);
      text-align: center;
      color: #333;
    }

    header {
      background-color: #0288d1;
      color: white;
      padding: 20px 0;
      font-size: 1.5em;
      box-shadow: 0 2px 5px rgba(0,0,0,0.2);
    }

    .container {
      display: flex;
      justify-content: center;
      flex-wrap: wrap;
      gap: 20px;
      padding: 20px;
    }

    .card {
      background: white;
      border-radius: 12px;
      box-shadow: 0 6px 15px rgba(0, 0, 0, 0.1);
      padding: 20px;
      width: 220px;
      transition: transform 0.2s ease;
    }

    .card:hover {
      transform: scale(1.05);
    }

    .card h2 {
      margin: 0 0 10px;
      font-size: 1.2em;
    }

    .value {
      font-size: 2.2em;
      font-weight: bold;
    }

    .control-card {
      margin: 0 auto;
      margin-top: 10px;
      background: #fffde7;
    }

    .btn {
      padding: 10px 20px;
      font-size: 16px;
      margin: 8px;
      border: none;
      border-radius: 8px;
      cursor: pointer;
      transition: 0.3s;
    }

    .btn-on {
      background-color: #4caf50;
      color: white;
    }

    .btn-on:hover {
      background-color: #388e3c;
    }

    .btn-off {
      background-color: #f44336;
      color: white;
    }

    .btn-off:hover {
      background-color: #c62828;
    }

    footer {
      margin-top: 40px;
      padding: 12px;
      color: #666;
      font-size: 0.9em;
    }

    .suhu {
      background-color: #e87676;
    }

    .suhu h2,
    .suhu .value,
    .suhu div {
      color: white;
    }

    .kelembaban {
      background-color: #42a7f5;
    }

    .kelembaban h2,
    .kelembaban .value,
    .kelembaban div {
      color: white;
    }

    .value-row {
      display: flex;
      justify-content: center;
      align-items: baseline;
      gap: 6px;
      color: white;
    }

    @media (max-width: 600px) {
      .container {
        flex-direction: column;
        align-items: center;
      }

      .card {
        width: 90%;
      }
    }
  </style>
</head>
<body>
  <header>
    Monitoring & Controlling System
  </header>

  <div class="container">
    <div class="card suhu">
      <h2>🌡️ Suhu</h2>
      <div class="value-row">
        <div class="value" id="temperature">0</div>
        <div>°C</div>
      </div>
    </div>

    
    <div class="card kelembaban">
      <h2>💧 Kelembaban</h2>
      <div class="value-row">
        <div class="value" id="humidity">0</div>
        <div>%</div>
      </div>

    </div>
  </div>

  <div class="card control-card">
    <h2>💡 Kontrol Lampu</h2>
    <button class="btn btn-on" onclick="toggleRelay('on')">ON</button>
    <button class="btn btn-off" onclick="toggleRelay('off')">OFF</button>
  </div>

  <footer>
  <h3>Digital Explorer</h3>
  <h3>Himpunan Mahasiswa Jurusan Bisnis dan Informatika</h3>
  <p>Support by: <strong>CV. Jayla Tech.ID</strong></p>
  </footer>

  <script>
    function fetchData() {
      fetch("/dht")
        .then(response => response.json())
        .then(data => {
          document.getElementById("temperature").innerText = data.temp;
          document.getElementById("humidity").innerText = data.humi;
        });
    }

    function toggleRelay(state) {
      fetch("/relay?state=" + state);
    }

    setInterval(fetchData, 2000); 
    window.onload = fetchData;
  </script>
</body>
</html>
)=====";


float currentTemp = 0.0;
float currentHumi = 0.0;
unsigned long lastDHTRead = 0;
const unsigned long dhtInterval = 2000; 


void handleRoot() {
  server.send_P(200, "text/html", MAIN_page);
}

void handleDHT() {
  String json = "{\"temp\": \"" + String(currentTemp, 1) + "\", \"humi\": \"" + String(currentHumi, 1) + "\"}";
  server.send(200, "application/json", json);

  Serial.print("Kirim ke web: ");
  Serial.print(currentTemp);
  Serial.print(" °C | ");
  Serial.print(currentHumi);
  Serial.println(" %");

}

void handleRelay() {
  if (server.hasArg("state")) {
    String state = server.arg("state");
    if (state == "on") {
      digitalWrite(RELAY_PIN1, LOW);
      relayState = true;
    } else if (state == "off") {
      digitalWrite(RELAY_PIN1, HIGH);
      relayState = false;
    }
  }
  server.send(200, "text/plain", "OK");
}

void setup() {
  Serial.begin(9600);
  dht.begin();
  pinMode(RELAY_PIN1, OUTPUT);
  digitalWrite(RELAY_PIN1, HIGH);
  pinMode(RELAY_PIN2, OUTPUT);
  digitalWrite(RELAY_PIN2, HIGH);

  WiFi.begin(ssid, password);

  // WiFiManager
  // WiFiManager wm;
  // wm.resetSettings();  

  // bool res = wm.autoConnect("Server Helga", "12345678");

  // if (!res) {
  //   Serial.println("Failed to connect");
  //   ESP.restart();
  // } else {
  //   Serial.println("Connected to WiFi!");
  //   Serial.print("IP Address: ");
  //   Serial.println(WiFi.localIP());  
  // }
  // WiFiManager

  Serial.println("\nTerhubung: " + WiFi.localIP().toString());

  server.on("/", handleRoot);
  server.on("/dht", handleDHT);
  server.on("/relay", handleRelay);

  server.begin();
  Serial.println("Web server dimulai.");
}

void loop() {
  server.handleClient(); 

  unsigned long now = millis();
  if (now - lastDHTRead >= dhtInterval) {
    lastDHTRead = now;
    float temp = dht.readTemperature();
    float humi = dht.readHumidity();
    if (!isnan(temp) && !isnan(humi)) {
      currentTemp = temp;
      currentHumi = humi;
    }
  }

  if (currentTemp >= 33.0) {
    digitalWrite(RELAY_PIN2, LOW);
  } else {
    digitalWrite(RELAY_PIN2, HIGH);
  }
  
}
