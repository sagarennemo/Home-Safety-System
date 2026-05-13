#include "DHT.h"
#include "TFT_eSPI.h"
#include "Seeed_FS.h"
#include "Seeed_mbedtls.h"
//libraries related to mqtt
#include <rpcWiFi.h>
#include <WiFiClient.h>
#include <MQTTClient.h>

WiFiClient net;
TFT_eSPI tft;


//SENSOR PINS
int loudness;
int speakerPin = D6;
int loudnessPin = A0;
int motionPin = D5;
int flamePin = D3;
int redLedPin = D7;

enum SystemState { NORMAL, WARNING, ALARM };
SystemState currentState = NORMAL;

//Temp&Hum SetUp
#define DHTPIN 8
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);


//WiFi
const char* ssid = "Zaria";// here you must add your own hotspot name and password in the line below
const char* password = "Angelica";


// MQTT over WebSockets

MQTTClient mqttClient(256);

// Arm/disarm state + debounce tracking
bool isArmed = false;
bool lastButtonState = HIGH;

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
    Serial.println("MQTT: reconnecting...");


    if (mqttClient.connect("wio-client-123")) {
      Serial.println("MQTT connected!");
    } else {
      Serial.print("Failed, error: ");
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
  mqttReconnect();
}

void loop() {
  // To keep the mqtt and websockets
  
  mqttClient.loop();
  mqttReconnect();

  bool currentButtonState = digitalRead(WIO_KEY_A);
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    isArmed = !isArmed;
    mqttClient.publish("home/wio/armed", isArmed ? "true" : "false");
  }
  lastButtonState = currentButtonState;

  // Sensor reading logic
  loudness = analogRead(loudnessPin);
  int motion = digitalRead(motionPin);
  int flame = digitalRead(flamePin);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();

  // TFT display
  tft.fillRect(20, 50, 280, 180, TFT_BLACK);
  tft.setCursor(20, 50);
  tft.print("Loudness: ");
  tft.print(loudness);


  tft.setCursor(20, 80);
  tft.print("Motion: ");
  tft.print(motion);


  tft.setCursor(20, 110);
  tft.print("Temp: ");
  tft.print(temperature);
  tft.print(" C");


  tft.setCursor(20, 140);
  tft.print("Humidity: ");
  tft.print(humidity);
  tft.print(" %");

  tft.setCursor (20, 170);
  tft.print("Flame: ");
  tft.print(flame);

  tft.setCursor(20, 200);
  tft.setTextColor(isArmed ? TFT_RED : TFT_GREEN, TFT_BLACK);
  tft.print("Armed: ");
  tft.print(isArmed ? "YES" : "NO");
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  
  // System State Determination

  if (isArmed) { 
    if ((flame == 1) || (motion == HIGH) || (loudness >= 200) || (temperature > 50 || temperature < 5) || (humidity > 70 || humidity < 5)) {
      currentState = ALARM;
    } else if ((temperature > 40 || temperature < 10 || humidity > 60 || humidity < 10) || (loudness >= 120)) {
      currentState = WARNING;
    } else {
    currentState = NORMAL;
  }
  } else {
    currentState = NORMAL;
  }

  // Respond to state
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
  
  // JSON
  String payload = "{";
  payload += "\"loudness\":" + String(loudness) + ",";
  payload += "\"motion\":" + String(motion) + ",";
  payload += "\"temperature\":" + String(temperature) + ",";
  payload += "\"humidity\":" + String(humidity) + ",";
  payload += "\"flame\":" + String(flame);
  payload += ",\"armed\":" + String(isArmed ? "true" : "false");
  payload += "}";


  // Publish
  bool ok = mqttClient.publish("home/wio/sensors", payload);
  

  if (!ok) {
    logError("MQTT ERROR: publish failed");
  }

  
  delay(200);
}


