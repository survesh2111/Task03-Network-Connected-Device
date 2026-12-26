#include <WiFi.h>
#include <PubSubClient.h>
#include <DHTesp.h>

// Sensor and button pins
#define DHT_PIN 15
#define BUTTON_PIN 4

// WiFi details for Wokwi
const char* ssid = "Wokwi-GUEST";
const char* password = "";

// MQTT broker
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;
const char* mqtt_topic = "task03/networkdevice/sensor";

WiFiClient espClient;
PubSubClient mqtt(espClient);
DHTesp dht;

// Offline data buffer
struct Reading {
  char data[100];
};

Reading bufferData[10];
int head = 0;
int tail = 0;
int bufferCount = 0;

// Timing
unsigned long lastReading = 0;
unsigned long lastReconnect = 0;
const unsigned long readingInterval = 5000;

// Button state
bool offlineMode = false;
bool previousButton = HIGH;

void addToBuffer(const char* message) {
  if (bufferCount == 10) {
    head = (head + 1) % 10;
    bufferCount--;
    Serial.println("Buffer full: oldest reading dropped");
  }

  strcpy(bufferData[tail].data, message);
  tail = (tail + 1) % 10;
  bufferCount++;

  Serial.print("Stored offline. Buffer count: ");
  Serial.println(bufferCount);
}

void connectWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
}

void connectMQTT() {
  if (!mqtt.connected() && WiFi.status() == WL_CONNECTED) {
    String clientId = "ESP32-Task03-" +
                      String((uint32_t)ESP.getEfuseMac(), HEX);

    if (mqtt.connect(clientId.c_str())) {
      Serial.println("MQTT connected!");
    } else {
      Serial.print("MQTT failed: ");
      Serial.println(mqtt.state());
    }
  }
}

void publishReading(const char* message) {
  if (mqtt.connected()) {
    if (mqtt.publish(mqtt_topic, message)) {
      Serial.print("Published: ");
      Serial.println(message);
    } else {
      addToBuffer(message);
    }
  } else {
    addToBuffer(message);
  }
}

void sendBufferedData() {
  while (mqtt.connected() && bufferCount > 0) {
    if (mqtt.publish(mqtt_topic,
                     bufferData[head].data)) {
      Serial.print("Sent buffered data: ");
      Serial.println(bufferData[head].data);

      head = (head + 1) % 10;
      bufferCount--;
    } else {
      break;
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  dht.setup(DHT_PIN, DHTesp::DHT22);

  mqtt.setServer(mqtt_server, mqtt_port);

  connectWiFi();

  Serial.println("Task 03 Started");
}

void loop() {

  // Button controls simulated network outage
  bool buttonState = digitalRead(BUTTON_PIN);

  if (buttonState == LOW && previousButton == HIGH) {
    offlineMode = true;
    WiFi.disconnect(false, false);
    mqtt.disconnect();

    Serial.println("Network disconnected - buffering enabled");
  }

  if (buttonState == HIGH && previousButton == LOW) {
    offlineMode = false;
    Serial.println("Reconnecting to WiFi...");
    connectWiFi();
  }

  previousButton = buttonState;

  // Reconnect WiFi automatically
  if (!offlineMode && WiFi.status() != WL_CONNECTED) {
    if (millis() - lastReconnect >= 3000) {
      lastReconnect = millis();
      Serial.println("Retrying WiFi...");
      connectWiFi();
    }
  }

  // MQTT reconnection
  if (!offlineMode && WiFi.status() == WL_CONNECTED) {
    if (!mqtt.connected()) {
      if (millis() - lastReconnect >= 3000) {
        lastReconnect = millis();
        connectMQTT();
      }
    } else {
      mqtt.loop();
      sendBufferedData();
    }
  }

  // Read sensor every 5 seconds
  if (millis() - lastReading >= readingInterval) {
    lastReading = millis();

    TempAndHumidity data = dht.getTempAndHumidity();

    if (isnan(data.temperature) || isnan(data.humidity)) {
      Serial.println("Sensor reading failed!");
      return;
    }

    char message[100];

    snprintf(message, sizeof(message),
             "{\"temperature\":%.1f,\"humidity\":%.1f}",
             data.temperature, data.humidity);

    Serial.print("Sensor reading: ");
    Serial.println(message);

    publishReading(message);
  }

  delay(10);
}
