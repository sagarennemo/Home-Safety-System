#ifndef CONFIG_H
#define CONFIG_H

//libraries
#include "DHT.h"
#include "TFT_eSPI.h"
#include <rpcWiFi.h>
#include <WiFiClient.h>
#include <MQTTClient.h>
#include <ArduinoJson.h>

extern WiFiClient net;
extern TFT_eSPI tft;
extern MQTTClient mqttClient;

extern const char* ssid;
extern const char* password;
extern const char* TOPIC_CONFIG;

extern int speakerPin;
extern int loudnessPin;
extern int motionPin;
extern int flamePin;

extern int loudness;
extern int motion;
extern int flame;
extern float temperature;
extern float humidity;

extern float maxTemp;
extern float minTemp;
extern float maxHum;
extern float minHum;
extern int maxNoise;

extern bool loudnessEnabled;
extern bool motionEnabled;
extern bool flameEnabled;
extern bool tempAndHumEnabled;
extern bool systemArmed;
extern bool lastButtonState;

#define DHTPIN 7
#define DHTTYPE DHT11

extern DHT dht;

enum SystemState {
  NORMAL,
  WARNING,
  ALARM
};

extern SystemState currentState;

#endif