#include "config.h"

WiFiClient net;
TFT_eSPI tft;
MQTTClient mqttClient(256);

const char* TOPIC_CONFIG = "home/wio/config";

//Add your HOTSPOT SSID and password HERE, 
//ensure your HOTSPOT name does not contain dashes or apostrophes
const char* ssid = "SSID";//change field 
const char* password = "Password";//change field

//Signal pin connection
int speakerPin = D3;
int loudnessPin = A0;
int motionPin = D4;
int flamePin = D2;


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