#include "config.h"
#include "display_manager.h"

void connectWiFi() {
  WiFi.begin(ssid, password);

  Serial.print("Connecting to WiFi");

  int wifiAttempts = 0;

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);

    Serial.print(".");

    wifiAttempts++;

    if (wifiAttempts % 6 == 0) {
      logError("WiFi: still connecting...");
    }

    if (wifiAttempts > 30) {
      logError("WiFi ERROR: cannot connect");
      break;
    }
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
  }
}