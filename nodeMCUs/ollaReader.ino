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
const char* MQTT_TOPIC = "home/sensors/olla_1";

WiFiClient net;
MQTTClient mqtt(256);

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
  Serial.println(WiFi.macAddress() );
  
}
void connectMQTT() {
  Serial.print("Connecting to MQTT broker");

  while (!mqtt.connect("nodemcu-olla")) {
    Serial.print(".");
    delay(2000);
  }

  Serial.println("\nMQTT connected!");
}

const int COMMON_PIN = D0;
const int HIGH_PIN = D1;
const int LOW_PIN = D2;

const unsigned long PUBLISH_INTERVAL = 120 * 60 * 1000; //2hrs
unsigned long lastPublish = 0;

enum waterLevel { empty=0, low=1, high=2 };

bool lowWet, highWet;
int measure() {
  // ----- START MEASUREMENT -----
  // Prepare output
  digitalWrite(COMMON_PIN, LOW);
  pinMode(COMMON_PIN, OUTPUT);
  
  // Allow electrical signals to stabilize
  delay(30);

  // Read both probes
  lowWet = highWet = false;
  lowWet  = digitalRead(LOW_PIN) == LOW;
  highWet = digitalRead(HIGH_PIN) == LOW;

  // Remove voltage from common probe
  digitalWrite(COMMON_PIN, LOW);
  // Set GPIO to high impedance (floating)
  pinMode(COMMON_PIN, INPUT);

  if(highWet) return high;
  if(lowWet) return low;
  return empty;
}


void setup() {
  Serial.begin(115200);

  // Initial state: common probe disconnected electrically
  pinMode(COMMON_PIN, INPUT);

  // Measurement pins
  pinMode(LOW_PIN, INPUT_PULLUP);
  pinMode(HIGH_PIN, INPUT_PULLUP);

  // Connect to Wi-Fi
  connectWiFi();

  // Configure MQTT client
  mqtt.begin(MQTT_BROKER, MQTT_PORT, net);

  // Connect to broker
  connectMQTT();
}

int l = 0;
bool first = true;
void loop() {
  // Nothing happens here.
  // Measurement was performed only once.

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

    l = measure();

    String payload = String(l);

    if (mqtt.publish(MQTT_TOPIC, payload)) {
      Serial.print("Published level: ");
      Serial.println(l);
    } else {
      Serial.println("MQTT publish failed");
    }
  }
}