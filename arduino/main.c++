#include "DHT.h"
#include "TFT_eSPI.h"
#include "Seeed_FS.h"
#include "Seeed_mbedtls.h"
//libraries related to mqtt
#include <rpcWiFi.h>
#include <PubSubClient.h>
TFT_eSPI tft;


//SENSOR PINS
int loudness;
int speakerPin = D6;
int loudnessPin = A0;
int motionPin = D5;
//int flamePin = D8;
int redLedPin = D7;

//Temp&Hum SetUp
#define DHTPIN 8
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

//MQTT Configuration
const char* ssid = "Milica\'s Iphone";// here you must add your own hotspot name and password in the line below
const char* password = "micka2004";

const char* mqttServer = "test.mosquitto.org";//predefined broker, could possibly change later if its slow
const int mqttPort = 1883;

WiFiClient wifiClient;
PubSubClient client(wifiClient);

//Mqtt reconnecting connection error handling
void reconnect() {
  int attempts = 0;

  while (!client.connected()) {
    attempts++;

    Serial.print("MQTT: Attempt ");
    Serial.println(attempts);

    if (client.connect("WioTerminalClient")) {
      Serial.println("MQTT connected!");
      return;
    } else {
      logError("MQTT ERROR: cannot connect");
      delay(2000);
    }

    if (attempts > 10) {
      logError("MQTT ERROR: giving up for now");
      break;
    }
  }
}

void logError(const char* message) {
  Serial.println(message);

  tft.fillRect(0, 0, 320, 30, TFT_RED);
  tft.setCursor(5, 5);
  tft.setTextColor(TFT_WHITE, TFT_RED);
  tft.print(message);

  // Restore text color for normal UI
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void setup() {
//Display usage setup
  tft.begin();
  tft.setRotation(3); 
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

//PIN MODES
  pinMode(speakerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(motionPin, INPUT);
  pinMode(WIO_BUZZER, OUTPUT);
  //pinMode(flamePin, INPUT);

//Starts DHT11 Sensor(temp&hum)
  dht.begin();
  Serial.begin(115200);

//Wifi Connecting and error handling
  WiFi.begin(ssid, password);
  int wifiAttempts = 0;

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    wifiAttempts++;

  if (wifiAttempts % 6 == 0) {  // every 3 seconds
    logError("WiFi: still connecting...");
  }

  if (wifiAttempts > 30) {  // after ~15 seconds
    logError("WiFi ERROR: cannot connect");
    break;
  }
}

if (WiFi.status() == WL_CONNECTED) {
  Serial.println("WiFi connected!");
}

  //connecting mqtt
  client.setServer(mqttServer, mqttPort);
}

void loop() {

  // to ensure MQTT stays connected
  if(!client.connected()) reconnect();
  client.loop();

  //Reading Sensors
  loudness = analogRead(loudnessPin);  
  int motion = digitalRead(motionPin);
  //int flame = digitalRead(flamePin);
  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature();


  //printing on terminal
  tft.fillRect(20, 50, 200, 30, TFT_BLACK); 
  tft.setCursor(20, 50);
  tft.print("Loudness: ");
  tft.print(loudness);

  tft.setCursor(20,80);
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
 // tft.setCursor(20,140);
  //tft.print("Flame: ");
  //tft.print(flame);

//trigger logic for alarm
  if((motion == HIGH) || (loudness >= 900)){//add threshold values for alarm here
    tone(speakerPin, 2500);
    delay(50);
    tone(speakerPin, 1000);
    delay(50);
    digitalWrite(redLedPin, HIGH);
//trigger for warning/wio buzzer on
  } else if (loudness >= 200 ) {//add threshold values for warning state here
    digitalWrite(redLedPin, LOW);
    analogWrite(WIO_BUZZER, 128);
    delay(1000);
    analogWrite(WIO_BUZZER, 0);
    delay(1000);
    
  } else {
    noTone(speakerPin);
    digitalWrite(redLedPin, LOW);
  }

  //MQTT Publishing to JSON
  String payload = "{";
  payload += "\"loudness\":" + String(loudness) + ",";
  payload += "\"motion\":" + String(motion) + ",";
  payload += "\"temperature\":" + String(temperature) + ",";
  payload += "\"humidity\":" + String(humidity);
  payload += "}";

  bool ok = client.publish("home/wio/sensors", payload.c_str());

  if (!ok) {
    logError("MQTT ERROR: publish failed");
  }

  delay(200);
}
