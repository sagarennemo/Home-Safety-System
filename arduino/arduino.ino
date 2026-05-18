#include "config.h"
#include "wifi_manager.h"
#include "mqtt_handler.h"
#include "sensors.h"
#include "display_manager.h"
#include "alarm_system.h"

bool systemOperational = false; 

void setup() {
  Serial.begin(115200);

  setupDisplay();
  setupPins();
  setupSensors();

  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(10, 10);
  tft.setTextSize(2);
  tft.println("SYSTEM STARTUP");
  tft.setTextSize(1);

  bool sensorsOK = verifySensors();

  if (!sensorsOK) {
    systemOperational = false;
    displaySystemHalted();
    while(1) {
      delay(1000); 
    }
  }

  systemOperational = true;

  connectWiFi();
  setupMQTT();

  tft.fillScreen(TFT_BLACK);
  }

void loop() {
  if (!systemOperational){
    delay(1000);
    return;
  }

  mqttClient.loop();
  mqttReconnect();

  handleButtonToggle();
  
  readSensors();

  updateDisplay();

  determineSystemState();

  handleAlarmState();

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