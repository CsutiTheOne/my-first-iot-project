/*
  Title:  Interfacing Photocell or LDR into NodeMCU ESP8266
  Description:  Read LDR or Phot0resistor using ESP8266
  Author: donsky
  For:    www.donskytech.com
  Date:   September 20, 2022
*/

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <MQTT.h>

// Wi-Fi configuration
// const char* WIFI_SSID = "Csövesszag";
const char* WIFI_SSID = "SCH";
const char* WIFI_PASSWORD = "ritjL9WiSKdYLP5A";

// MQTT configuration
const char* MQTT_BROKER = "10.180.130.2";  // Raspberry Pi IP
const int MQTT_PORT = 1883;
const char* MQTT_TOPIC = "home/sensors/light";

WiFiClient net;
MQTTClient mqtt(256);

// Sensor configuration
const int SENSOR_PIN = A0;
const unsigned long PUBLISH_INTERVAL = 5 * 60 * 1000; //minutes
unsigned long lastPublish = 0;

void connectWiFi() {
  Serial.print("Connecting to Wi-Fi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWi-Fi connected!");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());
  Serial.println(WiFi.macAddress());
}
void connectMQTT() {
  Serial.print("Connecting to MQTT broker");

  while (!mqtt.connect("nodemcu-light")) {
    Serial.print(".");
    delay(2000);
  }

  Serial.println("\nMQTT connected!");
}

int sensorVal = 0;
int valssum = 0;
const size_t readings = 10;
size_t i;
int measureLight() {
  //Returns the light level reading from a photoresistor in %
  valssum = 0;
  for (i = 0; i < readings; i++) {
    valssum += map(analogRead(SENSOR_PIN), 0, 1024, 0, 100);
    delay(50);
  }
  return valssum / readings;
}

void setup() {
  Serial.begin(115200);

  // Connect to Wi-Fi
  connectWiFi();

  // Configure MQTT client
  mqtt.begin(MQTT_BROKER, MQTT_PORT, net);

  // Connect to broker
  connectMQTT();
}

int lightLevel = 0;
bool first = true;
void loop() {
  // Reconnect if Wi-Fi drops
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // Reconnect if MQTT drops
  if (!mqtt.connected()) {
    connectMQTT();
  }

  // Maintain MQTT connection
  mqtt.loop();

  // Publish sensor reading periodically
  if ((millis() - lastPublish >= PUBLISH_INTERVAL) || first) {
    first = false;
    lastPublish = millis();

    lightLevel = measureLight();

    String payload = String(lightLevel);

    if (mqtt.publish(MQTT_TOPIC, payload)) {
      Serial.print("Published light level: ");
      Serial.println(lightLevel);
    } else {
      Serial.println("MQTT publish failed");
    }
  }

  delay(10000);
}