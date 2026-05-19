#include "config.h"
#include "display_manager.h"

extern void updateDisplay();
extern MQTTClient mqttClient;

void setupPins() {
  pinMode(speakerPin, OUTPUT);
  pinMode(motionPin, INPUT);
  pinMode(WIO_BUZZER, OUTPUT);
  pinMode(flamePin, INPUT);
  pinMode(WIO_KEY_A, INPUT_PULLUP);
}

void setupSensors() {
  dht.begin();
  delay(2000);
}

void handleButtonToggle() {
  bool currentButtonState = digitalRead(WIO_KEY_A);

  if (lastButtonState == HIGH && currentButtonState == LOW) {
    systemArmed = !systemArmed;
    updateDisplay();

    String stateMsg = systemArmed ? "armed" : "disarmed";
    
    mqttClient.publish("home/wio/state", stateMsg);
    mqttClient.publish("home/vue/commands", stateMsg);
  }

  lastButtonState = currentButtonState;
}

void readSensors() {
    if (loudnessEnabled) {
    loudness = analogRead(loudnessPin);
  }

  if (motionEnabled) {
    motion = digitalRead(motionPin);
  }

  if (flameEnabled) {
    flame = digitalRead(flamePin);
  }
  if (tempAndHumEnabled) {
    humidity = dht.readHumidity();
    temperature = dht.readTemperature();
  }
}

bool verifySensors() {
  bool allCriticalOK = true;
  int failedCount = 0;
  String failedSensors = "";
  displayVerificationStart();
  
  dht.begin();
  delay(2000);
  float testTemp = dht.readTemperature();
  float testHum = dht.readHumidity();
  bool dhtOK = (!isnan(testTemp) && !isnan(testHum) && testTemp > -10 && testTemp < 80 && testHum >= 0 && testHum <= 100);
  displaySensorResult("Temp/Humidity", dhtOK, false);
  if (!dhtOK) {
    failedSensors += "DHT11 ";
    failedCount++;
  }

  displayVerificationSummary(failedCount, false, failedSensors.c_str());

  if (failedCount > 0) {
    Serial.println("=== SENSOR VERIFICATION FAILED ===");
    Serial.print("Failed sensors: ");
    Serial.println(failedSensors);
  } else {
    Serial.println("=== ALL SENSORS VERIFIED SUCCESSFULLY ===");
  }
  
  return true;
}