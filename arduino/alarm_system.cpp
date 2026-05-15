#include "alarm_system.h"
#include "config.h"
#include <Adafruit_NeoPixel.h>

#define RGB_LED_PIN D7
//for the RGB LED
Adafruit_NeoPixel rgbLed(1, RGB_LED_PIN, NEO_GRB + NEO_KHZ800);
// "helper" for speaker tone, cause tone() did not work
void playTone(int pin, int frequency, int durationMs) {

  long halfPeriod = 1000000L / frequency / 2;
  long endTime = millis() + durationMs;

  while (millis() < endTime) {

    digitalWrite(pin, HIGH);
    delayMicroseconds(halfPeriod);

    digitalWrite(pin, LOW);
    delayMicroseconds(halfPeriod);
  }
}

void determineSystemState() {

  if (systemArmed) {

    if (
      (flameEnabled && flame == 1) ||
      (motionEnabled && motion == HIGH) ||
      (loudnessEnabled && loudness >= 200) ||
      (tempAndHumEnabled && (temperature > 50 || temperature < 5)) ||
      (tempAndHumEnabled && (humidity > 70 || humidity < 5))
    ) {

      currentState = ALARM;

    } else if (
      (tempAndHumEnabled && (temperature > 40 || temperature < 10)) ||
      (tempAndHumEnabled && (humidity > 60 || humidity < 10)) ||
      (loudnessEnabled && loudness >= 120)
    ) {

      currentState = WARNING;

    } else {

      currentState = NORMAL;
    }
  } else {

    currentState = NORMAL;
  }
}

void handleAlarmState() {
  rgbLed.begin();

  if (systemArmed) {

    if (currentState == ALARM) {

      rgbLed.setPixelColor(0, rgbLed.Color(255, 0, 0));
      rgbLed.show();

      playTone(speakerPin, 3000, 1000);
      playTone(speakerPin, 1000, 50);

    } else if (currentState == WARNING) {

      rgbLed.setPixelColor(0, rgbLed.Color(255, 0, 0));
      rgbLed.show();

      analogWrite(WIO_BUZZER, 128);

      delay(50);

      analogWrite(WIO_BUZZER, 0);

    } else {

      rgbLed.setPixelColor(0, rgbLed.Color(0, 255, 0));
      rgbLed.show();

      analogWrite(WIO_BUZZER, 0);

      digitalWrite(speakerPin, LOW);
    }
  } else {

    rgbLed.setPixelColor(0, rgbLed.Color(0, 255, 0));
    rgbLed.show();
  }
}