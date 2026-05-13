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

  connectWiFi();

  setupMQTT();
}

void loop() {
  mqttClient.loop();
  mqttReconnect();

  handleButtonToggle();

  readSensors();

  updateDisplay();

  determineSystemState();

  handleAlarmState();

  publishSensorData();

  delay(1000);
}