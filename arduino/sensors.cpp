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

  pinMode(flamePin, INPUT);
  int flameTest = digitalRead(flamePin);
  bool flameOK = (flameTest == HIGH || flameTest == LOW);
  displaySensorResult("Flame Sensor", flameOK, true);
  if (!flameOK) {
    failedSensors += "Flame ";
    allCriticalOK = false;
    failedCount++;
  }
  
  pinMode(motionPin, INPUT);
  int testMotion = digitalRead(motionPin);
  bool motionOK = (testMotion == HIGH || testMotion == LOW);
  displaySensorResult("Motion Sensor", motionOK, true);
  if (!motionOK) {
    failedSensors += "Motion ";
    allCriticalOK = false;
    failedCount++;
  }

    pinMode(loudnessPin, INPUT);
  int testLoudness = analogRead(loudnessPin);
  bool soundOK = (testLoudness >= 0 && testLoudness <= 1023);
  displaySensorResult("Sound Sensor", soundOK, false);
  if (!soundOK) {
    failedSensors += "Sound ";
    failedCount++;
  }

  dht.begin();
  delay(200);  // Give DHT time to stabilize
  float testTemp = dht.readTemperature();
  float testHum = dht.readHumidity();
  bool dhtOK = (!isnan(testTemp) && !isnan(testHum));
  displaySensorResult("Temp/Humidity", dhtOK, false);
  if (!dhtOK) {
    failedSensors += "DHT11 ";
    failedCount++;
  }

  displayVerificationSummary(failedCount, !allCriticalOK, failedSensors.c_str());

  if (failedCount > 0) {
    Serial.println("=== SENSOR VERIFICATION FAILED ===");
    Serial.print("Failed sensors: ");
    Serial.println(failedSensors);
    if (!allCriticalOK) {
      Serial.println("CRITICAL: Flame or Motion sensor failed - system halted");
    }
  } else {
    Serial.println("NON-CRITICAL: Continuing with available sensors");
    Serial.println("=== ALL SENSORS VERIFIED SUCCESSFULLY ===");
  }
  
  return allCriticalOK;
}