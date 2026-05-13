#include "config.h"

WiFiClient net;
TFT_eSPI tft;
MQTTClient mqttClient(256);

const char* TOPIC_CONFIG = "home/wio/config";

const char* ssid = "Milica";
const char* password = "micka2004";

int speakerPin = D6;
int loudnessPin = A0;
int motionPin = D5;
int flamePin = D3;
int redLedPin = D7;

int loudness = 0;
int motion = 0;
int flame = 0;

float temperature = 0.0;
float humidity = 0.0;

float maxTemp = 40;
float minTemp = 10;
float maxHum = 60;
float minHum = 10;
int maxNoise = 150;

bool loudnessEnabled = true;
bool motionEnabled = true;
bool flameEnabled = true;
bool tempAndHumEnabled = true;
bool systemArmed = false;
bool lastButtonState = HIGH;

DHT dht(DHTPIN, DHTTYPE);

SystemState currentState = NORMAL;