#include "config.h"
#include "display_manager.h"

void setupPins() {
  pinMode(speakerPin, OUTPUT);
  pinMode(redLedPin, OUTPUT);
  pinMode(motionPin, INPUT);
  pinMode(WIO_BUZZER, OUTPUT);
  pinMode(flamePin, INPUT);
  pinMode(WIO_KEY_A, INPUT_PULLUP);
}

void setupSensors() {
  dht.begin();
}

void handleButtonToggle() {
  bool currentButtonState = digitalRead(WIO_KEY_A);

  if (lastButtonState == HIGH && currentButtonState == LOW) {
    systemArmed = !systemArmed;

    mqttClient.publish(
      "home/wio/state",
      systemArmed ? "armed" : "disarmed"
    );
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
  bool criticalOk = true;

  pinMode(flamePin, INPUT);
  int flameTest = digitalRead(flamePin);
  if (flameTest != 0 && flameTest != 1) {
    logError("FAIL: Flame Sensor");
    criticalOk = false;
  }

  pinMode(motionPin, INPUT);
  int motionTest = digitalRead(motionPin);
  if (motionTest != 0 && motionTest != 1) {
    logError("FAIL: Motion Sensor");
    criticalOk = false;
  }

  int loudnessTest = analogRead(loudnessPin);
  if (loudnessTest < 0 || loudnessTest > 1023) {
    logError("Warning: Loudness Sensor failed");
  }

  float tempTest = dht.readTemperature();
  float humTest = dht.readHumidity();
  if (isnan(tempTest) || isnan(humTest)) {
    logError("Warning: Temp/Hum Sensor failed");
  }

  return criticalOk;
}