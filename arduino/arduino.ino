#include "config.h"
#include "wifi_manager.h"
#include "mqtt_handler.h"
#include "sensors.h"
#include "display_manager.h"
#include "alarm_system.h"

void setup() {
  Serial.begin(115200);

  setupDisplay();
  setupPins();
  setupSensors();

  systemReady = verifySensors();

  connectWiFi();

  setupMQTT();
}

void loop() {
  if (!systemReady){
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