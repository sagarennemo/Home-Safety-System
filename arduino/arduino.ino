#include "DHT.h"
#include "TFT_eSPI.h"
#include "Seeed_FS.h"
#include "Seeed_mbedtls.h"
//libraries related to mqtt
#include <rpcWiFi.h>
#include <WiFiClient.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>

WiFiClient net;
TFT_eSPI tft;

//==========================Topics===============================
const char* TOPIC_CONFIG = "home/wio/config";

//SENSOR PINS
int speakerPin = D6;
int loudnessPin = A0;
int motionPin = D5;
int flamePin = D3;
int redLedPin = D7;

// Sensor values (globals so they persist between loop iterations)
int loudness = 0;
int motion = 0;
int flame = 0;
float temperature = 0.0;
float humidity = 0.0;

enum SystemState { NORMAL, WARNING, ALARM };
SystemState currentState = NORMAL;

//Temp&Hum SetUp
#define DHTPIN 8
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

//Default thresholds
float maxTemp = 40;
float minTemp = 10;
float maxHum = 60;
float minHum = 10;
int maxNoise = 150;

// Will be overridden by vue on connect
bool loudnessEnabled = true;
bool motionEnabled = true;
bool flameEnabled = true;
bool tempAndHumEnabled = true;
bool systemArmed = false;
bool lastButtonState = HIGH;

// MQTT over WebSockets
MQTTClient mqttClient(256);

void handleConfig(String payload) {

  Serial.println("Parsing config...");

  StaticJsonDocument<256> doc;
  DeserializationError error = deserializeJson(doc, payload);

  if (error) {
    Serial.println("JSON parse failed");
    return;
  }

  maxTemp = doc["thresholds"]["maxTemp"] | 40;
  minTemp = doc["thresholds"]["minTemp"] | 10;
  maxHum  = doc["thresholds"]["maxHum"]  | 60;
  minHum  = doc["thresholds"]["minHum"]  | 10;
  maxNoise = doc["thresholds"]["maxNoise"] | 150;

  Serial.println("Updated thresholds:");
  Serial.println(maxTemp);
  Serial.println(minTemp);
  Serial.println(maxHum);
  Serial.println(minHum);
  Serial.println(maxNoise);
}

void onMessage(String &topic, String &payload) {

  Serial.println("=== MQTT MESSAGE RECEIVED ===");
  Serial.print("Topic: ");
  Serial.println(topic);

  Serial.print("Payload: ");
  Serial.println(payload);

  if (topic == TOPIC_CONFIG) {
    handleConfig(payload);
  }
  if (topic == "home/vue/commands") {
    systemArmed = (payload == "armed");
    mqttClient.publish("home/wio/state", systemArmed ? "armed" : "disarmed");
  }
  if (topic == "home/vue/motion") {
    motionEnabled = (payload == "on");
    mqttClient.publish("home/wio/sensorstate/motion", motionEnabled ? "on" : "off");
  }
  if (topic == "home/vue/sound") {
    loudnessEnabled = (payload == "on");
    mqttClient.publish("home/wio/sensorstate/sound", loudnessEnabled ? "on" : "off");
  }
  if (topic == "home/vue/flame") {
    flameEnabled = (payload == "on");
    mqttClient.publish("home/wio/sensorstate/flame", flameEnabled ? "on" : "off");
  }
  if (topic == "home/vue/temp_and_hum") {
    tempAndHumEnabled = (payload == "on");
    mqttClient.publish("home/wio/sensorstate/temp_and_hum", tempAndHumEnabled ? "on" : "off");
  }
}


//WiFi
const char* ssid = "Milica";// here you must add your own hotspot name and password in the line below
const char* password = "micka2004";


// Error display
void logError(const char* message) {
  Serial.println(message);


  tft.fillRect(0, 0, 320, 30, TFT_RED);
  tft.setCursor(5, 5);
  tft.setTextColor(TFT_WHITE, TFT_RED);
  tft.print(message);


  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}


//Mqtt reconnecting connection error handling
void mqttReconnect() {

  if (!mqttClient.connected()) {

    Serial.println("MQTT reconnecting...");

    if (mqttClient.connect("wio-client-123")) {

      Serial.println("MQTT connected!");

      bool subOK = mqttClient.subscribe(TOPIC_CONFIG);
      bool subVue = mqttClient.subscribe("home/vue/+");
      Serial.print("Subscribe result: ");
      Serial.println(subOK ? "SUCCESS" : "FAILED");
      Serial.println(subVue ? "SUCCESS" : "FAILED");


    } else {
      Serial.print("MQTT failed, error: ");
      Serial.println(mqttClient.lastError());
    }
  }
}

// "helper" for speaker tone, cause tone() did not work
void playTone(int pin, int frequency, int durationMs) {
  long halfPeriod = 1000000L / frequency / 2;  // microseconds, for duration of the sound
  long endTime = millis() + durationMs;
  while (millis() < endTime) {
    digitalWrite(pin, HIGH);
    delayMicroseconds(halfPeriod);
    digitalWrite(pin, LOW);
    delayMicroseconds(halfPeriod);
  }
}

void setup() {


//Display usage setup
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  Serial.begin(115200);

//PIN MODES
  pinMode(speakerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(motionPin, INPUT);
  pinMode(WIO_BUZZER, OUTPUT);
  pinMode(flamePin, INPUT);
  pinMode(WIO_KEY_A, INPUT_PULLUP);

//Starts DHT11 Sensor(temp&hum)
  dht.begin(); 
  



// WiFi
  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  int wifiAttempts = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    wifiAttempts++;

    if (wifiAttempts % 6 == 0) {
      logError("WiFi: still connecting...");
    }
    if (wifiAttempts > 30) {
      logError("WiFi ERROR: cannot connect");
      break;
    }
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
  }

  mqttClient.begin("broker.hivemq.com", 1883, net);
  mqttClient.onMessage(onMessage);
  mqttReconnect();
}

void loop() {
  // To keep the mqtt and websockets

  mqttClient.loop();
  mqttReconnect();

  bool currentButtonState = digitalRead(WIO_KEY_A);

  if (lastButtonState == HIGH && currentButtonState == LOW) {
    systemArmed = !systemArmed;
    mqttClient.publish("home/wio/state", systemArmed ? "armed" : "disarmed");
  }
  lastButtonState = currentButtonState;


  // Sensor reading logic
  if (loudnessEnabled){
    loudness = analogRead(loudnessPin);
  }
  if (motionEnabled){
    motion = digitalRead(motionPin);
  }
  if (flameEnabled){
    flame = digitalRead(flamePin);
  }

  if (tempAndHumEnabled){
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
  }


  // TFT display
  tft.fillRect(20, 50, 280, 180, TFT_BLACK);
  tft.setCursor(20, 50);
  tft.print("Loudness: ");
  tft.print(loudnessEnabled ? String(loudness) : "Disabled");


  tft.setCursor(20, 80);
  tft.print("Motion: ");
  tft.print(motionEnabled ? String(motion) : "Disabled");

  tft.setCursor(20, 110);
  tft.print("Temp: ");
  tft.print(tempAndHumEnabled ? String(temperature) : "Disabled");
  tft.print(tempAndHumEnabled ? " C" : "");


  tft.setCursor(20, 140);
  tft.print("Humidity: ");
  tft.print(tempAndHumEnabled ? String(humidity) : "Disabled");
  tft.print(tempAndHumEnabled ? " %" : "");


  tft.setCursor(20, 170);
  tft.print("Flame: ");
  tft.print(flameEnabled ? String(flame) : "Disabled");

  tft.setCursor(20, 200);
  tft.setTextColor(systemArmed ? TFT_RED : TFT_GREEN, TFT_BLACK);
  tft.print("Armed: ");
  tft.print(systemArmed ? "YES" : "NO");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  
  // System State Determination

  if (systemArmed) { 
    if ((flameEnabled && flame == 1) || (motionEnabled && motion == HIGH) || (loudnessEnabled && loudness >= 200) || (tempAndHumEnabled && (temperature > 50 || temperature < 5)) || (tempAndHumEnabled && (humidity > 70 || humidity < 5))) {
      currentState = ALARM;
    } else if ((tempAndHumEnabled && (temperature > 40 || temperature < 10)) || (tempAndHumEnabled && (humidity > 60 || humidity < 10)) || (loudnessEnabled && loudness >= 120)) {
      currentState = WARNING;
    } else {
    currentState = NORMAL;
  }
  } else {
    currentState = NORMAL;
  }

  // Respond to state
  if (systemArmed){
    if (currentState == ALARM) {
      digitalWrite(redLedPin, HIGH);
      playTone(speakerPin, 3000, 1000);
      playTone(speakerPin, 1000, 50);
    } else if (currentState == WARNING) {
      digitalWrite(redLedPin, HIGH);
      analogWrite(WIO_BUZZER, 128);
      delay(50);
      analogWrite(WIO_BUZZER, 0);
      digitalWrite(redLedPin, LOW);
    } else {
      digitalWrite(redLedPin, LOW);
      analogWrite(WIO_BUZZER, 0);
      digitalWrite(speakerPin, LOW);
    }
  }
  // JSON
  String payload = "{";
  payload += "\"loudness\":" + (systemArmed && loudnessEnabled ? String(loudness) : "\"Disabled\"") + ",";
  payload += "\"motion\":" + (systemArmed && motionEnabled ? String(motion) : "\"disabled\"") + ",";
  payload += "\"temperature\":" + (systemArmed && tempAndHumEnabled ? String(temperature) : "\"disabled\"") + ",";
  payload += "\"humidity\":" + (systemArmed && tempAndHumEnabled ? String(humidity) : "\"disabled\"") + ",";
  payload += "\"flame\":"  + (systemArmed && flameEnabled ? String(flame) : "\"disabled\"") + ",";
  payload += "\"armed\":"  + String(systemArmed ? "true" : "false");
  payload += "}";

// Publish
bool ok = mqttClient.publish("home/wio/sensors", payload);

Serial.print("Publish: ");
Serial.println(ok ? "SUCCESS" : "FAIL");

Serial.println(payload);

  
  delay(1000);
}
