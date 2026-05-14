#include "config.h"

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