// Tahap 2: LED berkedip, ditambah Wi-Fi yang sudah tersimpan di alat.
#include <Arduino.h>
#include <WiFi.h>

#define LED 2      // sesuaikan dengan pin LED di board kalian
#define JEDA 1000  // milidetik

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
  WiFi.begin();  // sengaja kosong: memakai Wi-Fi yang tersimpan
  while (WiFi.status() != WL_CONNECTED && millis() < 60000) delay(100);
}

void loop() {
  digitalWrite(LED, HIGH);
  delay(JEDA);
  digitalWrite(LED, LOW);
  delay(JEDA);
  Serial.printf("Kedip, jeda %d ms, Wi-Fi %s\n", JEDA,
                WiFi.status() == WL_CONNECTED ? "tersambung" : "belum tersambung");
}
