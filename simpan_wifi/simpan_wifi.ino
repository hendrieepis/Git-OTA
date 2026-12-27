#include <WiFi.h>
#include "secrets.h"  // WIFI_SSID dan WIFI_PASS

void setup() {
  Serial.begin(115200);
  WiFi.begin(WIFI_SSID, WIFI_PASS);  // tersimpan di memori alat
  while (WiFi.status() != WL_CONNECTED) delay(100);
  Serial.println("Wi-Fi tersimpan");
}

void loop() {}
