#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>

// --- CONFIGURATION: EDIT THESE THREE LINES ---
const char* ssid = "Pixel 6a";
const char* password = "12345678";
const char* serverUrl = "http://10.28.30.168:5000/data";

// -- Define pins for the Ultrasonic Sensor --
const int trigPin = 5; // D1
const int echoPin = 4; // D2
// ---

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.print("MAC address: ");
  Serial.println(WiFi.macAddress());
}

void setup() {
  Serial.begin(115200);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  setup_wifi();
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    WiFiClient client;
    HTTPClient http;
    http.begin(client, serverUrl);
    http.addHeader("Content-Type", "application/json");

    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    long duration = pulseIn(echoPin, HIGH);
    float distance_cm = duration * 0.0343 / 2;

    if (distance_cm > 2 && distance_cm < 400) {
      String macAddr = WiFi.macAddress();
      String jsonPayload = "{\"device_mac\":\"" + macAddr + "\",\"distance_cm\":" + String(distance_cm) + "}";
      Serial.print("Sending payload: ");
      Serial.println(jsonPayload);
      
      int httpResponseCode = http.POST(jsonPayload);
      if (httpResponseCode > 0) {
        Serial.print("HTTP Response code: ");
        Serial.println(httpResponseCode);
      } else {
        Serial.print("Error code: ");
        Serial.println(httpResponseCode);
      }
    } else {
      Serial.println("Invalid sensor reading, not sending.");
    }
    http.end();
  }
  delay(10000);
}