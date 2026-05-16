#include <WiFi.h>
#include <WebSocketsServer.h>
#include <ArduinoJson.h>
#include "DHT.h"

// ─── WiFi Credentials ───────────────────────────────────────
const char* ssid     = "YOUR_WIFI_NAME";   // <-- change this
const char* password = "YOUR_WIFI_PASS";   // <-- change this

// ─── DHT22 Setup ────────────────────────────────────────────
#define DHTPIN  4       // GPIO pin connected to DHT22 data
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// ─── WebSocket Server on port 81 ────────────────────────────
WebSocketsServer webSocket = WebSocketsServer(81);

// ─── Timing ─────────────────────────────────────────────────
unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 2000; // 2 seconds

// ─── WebSocket event handler ─────────────────────────────────
void onWebSocketEvent(uint8_t clientNum, WStype_t type, uint8_t* payload, size_t length) {
  switch (type) {
    case WStype_CONNECTED:
      Serial.printf("[WS] Client #%u connected\n", clientNum);
      break;
    case WStype_DISCONNECTED:
      Serial.printf("[WS] Client #%u disconnected\n", clientNum);
      break;
    default:
      break;
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("\n=== ESP32 DHT22 WebSocket Server ===");

  // Start DHT sensor
  dht.begin();
  Serial.println("[DHT] Sensor initialized");

  // Connect to WiFi
  Serial.printf("[WiFi] Connecting to %s", ssid);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[WiFi] Connected!");
  Serial.print("[WiFi] IP Address: ");
  Serial.println(WiFi.localIP());
  Serial.println("[HINT] Enter this in the dashboard: ws://" + WiFi.localIP().toString() + ":81");

  // Start WebSocket server
  webSocket.begin();
  webSocket.onEvent(onWebSocketEvent);
  Serial.println("[WS] WebSocket server started on port 81");
}

void loop() {
  // Keep WebSocket alive
  webSocket.loop();

  unsigned long now = millis();

  // Read and send sensor data every READ_INTERVAL ms
  if (now - lastReadTime >= READ_INTERVAL) {
    lastReadTime = now;

    float humidity    = dht.readHumidity();
    float temperature = dht.readTemperature(); // Celsius

    // Check for failed reading
    if (isnan(humidity) || isnan(temperature)) {
      Serial.println("[DHT] ERROR: Failed to read from sensor!");
      return;
    }

    // Print to Serial Monitor
    Serial.printf("[DHT] Temp: %.1f °C  |  Humidity: %.1f %%\n", temperature, humidity);

    // Build JSON string
    StaticJsonDocument<128> doc;
    doc["temperature"] = round(temperature * 10.0) / 10.0;
    doc["humidity"]    = round(humidity    * 10.0) / 10.0;

    String jsonStr;
    serializeJson(doc, jsonStr);

    // Broadcast to all connected dashboard clients
    webSocket.broadcastTXT(jsonStr);
  }
}