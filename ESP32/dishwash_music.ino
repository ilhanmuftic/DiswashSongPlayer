#include <WiFi.h>
#include <PubSubClient.h>

// ====== Wi-Fi config ======
const char* ssid = "Muftic";
const char* password = "nemainterneta";

// ====== MQTT config ======
const char* mqtt_server = "192.168.0.27";
const int mqtt_port = 1883;
const char* mqtt_topic = "music/play";

// ====== Ultrasonic pins ======
#define TRIG_PIN 5
#define ECHO_PIN 18

// ====== Global objects ======
WiFiClient espClient;
PubSubClient client(espClient);

unsigned long objectDetectedStart = 0;
bool objectInRange = false;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  Serial.print("[WiFi] Connecting");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\n[WiFi] ✅ Connected!");
  Serial.print("[WiFi] IP address: ");
  Serial.println(WiFi.localIP());
}

void connectMQTT() {
  while (!client.connected()) {
    Serial.print("[MQTT] Connecting...");
    if (client.connect("esp32-sensor")) {
      Serial.println("✅ connected");
    } else {
      Serial.print("❌ failed, rc=");
      Serial.print(client.state());
      Serial.println(" retrying in 5 seconds");
      delay(5000);
    }
  }
}

float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // timeout 30ms
  float distance = duration * 0.034 / 2;
  return distance;
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  connectWiFi();
  client.setServer(mqtt_server, mqtt_port);
  connectMQTT();
}

void loop() {
  if (!client.connected()) connectMQTT();
  client.loop();

  float distance = getDistance();
  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 && distance < 80) {
    if (!objectInRange) {
      objectDetectedStart = millis();
      objectInRange = true;
    } else if (millis() - objectDetectedStart >= 10000) {
      Serial.println("[EVENT] Object detected >10s — sending MQTT message!");
      client.publish(mqtt_topic, "play_music");
      objectInRange = false; // prevent repeated sends
    }
  } else {
    objectInRange = false;
  }

  delay(500);
}
