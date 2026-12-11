
#include <SoftwareSerial.h>
#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// Serial communication between STM32 and NodeMCU
SoftwareSerial stmSerial(D7, D8);  // RX, TX

String incomingLine = "";

// WiFi credentials - Replace with your own credentials
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

// MQTT Broker settings
const char* mqtt_server = "broker.mqtt.cool";
const char* topic = "sensor/data";

WiFiClient espClient;
PubSubClient client(espClient);

// MQTT reconnect timer
unsigned long lastReconnectAttempt = 0;
const unsigned long reconnectInterval = 5000;

void setup() {
  Serial.begin(9600);
  stmSerial.begin(9600);

  delay(10000);
  Serial.println("NodeMCU Ready");

  setupWiFi();
  client.setServer(mqtt_server, 1883);
}

void loop() {
  if (!client.connected()) {
    unsigned long now = millis();

    if (now - lastReconnectAttempt > reconnectInterval) {
      lastReconnectAttempt = now;
      reconnectMQTT();
    }
  } else {
    client.loop();
  }

  // Always read data from STM32
  while (stmSerial.available()) {
    char c = stmSerial.read();

    if (c == '\n') {
      parseData(incomingLine);
      incomingLine = "";
    } else if (c != '\r') {
      incomingLine += c;
    }
  }
}

void setupWiFi() {
  delay(10);

  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  int retries = 0;

  while (WiFi.status() != WL_CONNECTED && retries < 20) {
    delay(500);
    Serial.print(".");
    retries++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected. IP address:");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\nFailed to connect to WiFi.");
  }
}

void reconnectMQTT() {
  Serial.print("Attempting MQTT connection... ");

  if (client.connect("MITAppClient1")) {
    Serial.println("MQTT connected");
  } else {
    Serial.print("MQTT failed, rc=");
    Serial.println(client.state());
  }
}

void parseData(String data) {
  float ppm1, ppm2, value1, value2;
  int buzzer, led1, led2, led3, relay;

  String parts[9];
  int idx = 0;

  while (data.length() > 0 && idx < 9) {
    int spaceIndex = data.indexOf(' ');

    if (spaceIndex == -1) {
      parts[idx++] = data;
      break;
    } else {
      parts[idx++] = data.substring(0, spaceIndex);
      data = data.substring(spaceIndex + 1);
    }
  }

  if (idx == 9) {
    ppm1 = parts[0].toFloat();
    ppm2 = parts[1].toFloat();
    value1 = parts[2].toFloat();
    value2 = parts[3].toFloat();
    buzzer = parts[4].toInt();
    led1 = parts[5].toInt();
    led2 = parts[6].toInt();
    led3 = parts[7].toInt();
    relay = parts[8].toInt();

    // Print received data to Serial Monitor
    Serial.print("PPM1: ");
    Serial.print(ppm1);
    Serial.print(" | PPM2: ");
    Serial.print(ppm2);
    Serial.print(" | Temp: ");
    Serial.print(value1);
    Serial.print(" | Hum: ");
    Serial.print(value2);
    Serial.print(" | Buzzer: ");
    Serial.print(buzzer);
    Serial.print(" | LEDs: ");
    Serial.print(led1);
    Serial.print(led2);
    Serial.print(led3);
    Serial.print(" | Relay: ");
    Serial.println(relay);

    // Publish data only when MQTT is connected
    if (client.connected()) {
      String payload = "{";

      payload += "\"ppm1\":" + String(ppm1, 2) + ",";
      payload += "\"ppm2\":" + String(ppm2, 2) + ",";
      payload += "\"temp\":" + String(value1, 2) + ",";
      payload += "\"hum\":" + String(value2, 2) + ",";
      payload += "\"buzzer\":" + String(buzzer) + ",";
      payload += "\"led1\":" + String(led1) + ",";
      payload += "\"led2\":" + String(led2) + ",";
      payload += "\"led3\":" + String(led3) + ",";
      payload += "\"relay\":" + String(relay);

      payload += "}";

      client.publish(topic, payload.c_str());
    }
  } else {
    Serial.println("Incomplete data received.");
  }
}
