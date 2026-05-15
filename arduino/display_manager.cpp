#include "config.h"

void setupDisplay() {
  tft.begin();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void logError(const char* message) {
  Serial.println(message);

  tft.fillRect(0, 0, 320, 30, TFT_RED);

  tft.setCursor(5, 5);
  tft.setTextColor(TFT_WHITE, TFT_RED);
  tft.print(message);

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void updateDisplay() {
  tft.fillRect(20, 50, 280, 180, TFT_BLACK);

  tft.setCursor(20, 50);
  tft.print("Loudness: ");
  tft.print(loudnessEnabled ? String(loudness) : "Disabled");

  tft.setCursor(20, 80);
  tft.print("Motion: ");
  tft.print(motionEnabled ? String(motion) : "Disabled");

  tft.setCursor(20, 110);
  tft.print("Temp: ");
  tft.print(tempAndHumEnabled ? String(temperature) : "Disabled");
  tft.print(tempAndHumEnabled ? " C" : "");

  tft.setCursor(20, 140);
  tft.print("Humidity: ");
  tft.print(tempAndHumEnabled ? String(humidity) : "Disabled");
  tft.print(tempAndHumEnabled ? " %" : "");

  tft.setCursor(20, 170);
  tft.print("Flame: ");
  tft.print(flameEnabled ? String(flame) : "Disabled");

  tft.setCursor(20, 200);

  tft.setTextColor(
    systemArmed ? TFT_RED : TFT_GREEN,
    TFT_BLACK
  );

  tft.print("Armed: ");
  tft.print(systemArmed ? "YES" : "NO");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}