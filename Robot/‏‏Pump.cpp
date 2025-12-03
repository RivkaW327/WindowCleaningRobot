#include "Pump.h"
#include "Config.h"

void initPump() {
  pinMode(PUMP_PIN1, OUTPUT);
  pinMode(PUMP_PIN2, OUTPUT);
  Serial.println("Pump initialized");
}

void runWaterPump(int durationMillis) {
  Serial.println("Water pump ON");
  digitalWrite(PUMP_PIN1, HIGH);
  digitalWrite(PUMP_PIN2, LOW);
  delay(durationMillis);
  digitalWrite(PUMP_PIN1, LOW);
  digitalWrite(PUMP_PIN2, LOW);
  Serial.println("Water pump OFF");
}
