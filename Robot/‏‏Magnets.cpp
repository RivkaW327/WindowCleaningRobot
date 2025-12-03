#include "Magnets.h"
#include "Config.h"
#include <HTTPClient.h>

void turnMagnetOn() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin("http://" + String(magnetControllerIP) + "/turnMagnetOn");
    http.GET();
    http.end();
    Serial.println("Magnet ON");
  }
}

void turnMagnetOff() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin("http://" + String(magnetControllerIP) + "/turnMagnetOff");
    http.GET();
    http.end();
    Serial.println("Magnet OFF");
  }
}
