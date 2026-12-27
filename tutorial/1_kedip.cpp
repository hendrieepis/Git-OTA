// Tahap 1: LED berkedip. Belum ada Wi-Fi, belum ada OTA.
#include <Arduino.h>

#define LED 2      // sesuaikan dengan pin LED di board kalian
#define JEDA 1000  // milidetik

void setup() {
  Serial.begin(115200);
  pinMode(LED, OUTPUT);
}

void loop() {
  digitalWrite(LED, HIGH);
  delay(JEDA);
  digitalWrite(LED, LOW);
  delay(JEDA);
  Serial.printf("Kedip, jeda %d ms\n", JEDA);
}
