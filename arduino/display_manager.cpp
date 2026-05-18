#include "config.h"
#include "display_manager.h"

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
  tft.setTextSize(1);
  tft.setTextColor(TFT_WHITE, TFT_RED);
  tft.print(message);

  tft.setTextSize(2);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void updateDisplay() {
  tft.fillRect(20, 50, 280, 180, TFT_BLACK);

  tft.setTextSize(2);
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
  tft.setTextSize(2);
  tft.setTextColor(
    systemArmed ? TFT_RED : TFT_GREEN,
    TFT_BLACK
  );

  tft.print("Armed: ");
  tft.print(systemArmed ? "YES" : "NO");

  tft.setTextColor(TFT_WHITE, TFT_BLACK);
}

void displayVerificationStart() {
  tft.fillRect(0, 30, 320, 200, TFT_BLACK);
  tft.setCursor(10, 40);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setTextSize(2);
  tft.println("Verifying Sensors...");
  delay(1000);
}

void displaySensorResult (const char* sensorName, bool passed, bool isCritical) {
  static int lineNum = 70;

  tft.setCursor(10, lineNum);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.print(sensorName);
  tft.print(": ");
  tft.setTextSize(2);
  if (passed) {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.println("OK");
  } else {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.println("FAILED");
  }
  
  lineNum += 30;  
  delay(100);
}

void displayVerificationSummary(int failedCount, bool criticalFailed, const char* failedSensors) {
  tft.setTextColor(TFT_WHITE, TFT_BLACK);
  tft.setCursor(10, 200);
  
  if (failedCount > 0) {
    tft.setTextColor(TFT_RED, TFT_BLACK);
    tft.print("FAILED: ");
    tft.println(failedSensors);
    
    if (criticalFailed) {
      tft.setCursor(10, 220);
      tft.setTextColor(TFT_RED, TFT_BLACK);
      tft.print("CRITICAL ERROR!");
      tft.setCursor(10, 240);
      tft.print("System cannot start");
    }
  } else {
    tft.setTextColor(TFT_GREEN, TFT_BLACK);
    tft.println("ALL SENSORS OK!");
  }
  
  delay(500);
}

void displaySystemHalted() {
  tft.fillScreen(TFT_RED);
  tft.setTextColor(TFT_WHITE, TFT_RED);
  tft.setCursor(10, 60);
  tft.setTextSize(2);
  tft.println("SYSTEM HALTED");
  tft.setCursor(10, 100);
  tft.setTextSize(1);
  tft.println("Critical sensor failure");
  tft.setCursor(10, 130);
  tft.println("Check connections and");
  tft.setCursor(10, 150);
  tft.println("restart the system");
}