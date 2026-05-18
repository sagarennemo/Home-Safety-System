#ifndef CONFIG_H
#define CONFIG_H

#include "DHT.h"
#include "TFT_eSPI.h"
#include <rpcWiFi.h>
#include <WiFiClient.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>

extern WiFiClient net;
extern TFT_eSPI tft;
extern MQTTClient mqttClient;

// WIFI
extern const char* ssid;
extern const char* password;

// MQTT
extern const char* TOPIC_CONFIG;

// PINS
extern int speakerPin;
extern int loudnessPin;
extern int motionPin;
extern int flamePin;
extern int rgbClockPin;
extern int rgbDataPin;

// SENSOR VALUES
extern int loudness;
extern int motion;
extern int flame;
extern float temperature;
extern float humidity;

// THRESHOLDS
extern float maxTemp;
extern float minTemp;
extern float maxHum;
extern float minHum;
extern int maxNoise;

// SENSOR STATES
extern bool loudnessEnabled;
extern bool motionEnabled;
extern bool flameEnabled;
extern bool tempAndHumEnabled;
extern bool systemArmed;
extern bool lastButtonState;

// DHT
#define DHTPIN D0
#define DHTTYPE DHT11

extern DHT dht;

enum SystemState {
  NORMAL,
  WARNING,
  ALARM
};

extern SystemState currentState;

#endif