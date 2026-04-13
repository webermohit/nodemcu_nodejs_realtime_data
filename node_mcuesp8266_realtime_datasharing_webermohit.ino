#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

const char* ssid = ""; // enter your wifi router name
const char* password = ""; // enter password of that network

const char* serverUrl = "http://yourIP:3000/data";

void setup() {
  Serial.begin(115200);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting...");
  }

  Serial.println("WiFi Connected");
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;

    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");

    int sensorValue = random(20, 100);

    String jsonData = "{\"temperature\": " + String(sensorValue) + "}";

    int httpResponseCode = http.POST(jsonData);

    Serial.println(httpResponseCode);

    http.end();
  }

  delay(1000);
}