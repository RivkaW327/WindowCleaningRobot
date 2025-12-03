#include "Sensors.h"
#include "Config.h"

void initSensors() {
  pinMode(TRIG_PIN1, OUTPUT);
  pinMode(ECHO_PIN1, INPUT);
  pinMode(TRIG_PIN2, OUTPUT);
  pinMode(ECHO_PIN2, INPUT);
  pinMode(WATER_SENSOR_POWER, OUTPUT);
  digitalWrite(WATER_SENSOR_POWER, LOW);
  Serial.println("Sensors initialized");
}

int getDistance(int trigPin, int echoPin) {
  const int NUM_SAMPLES = 5;
  int validSamples = 0;
  long sumDistance = 0;
  
  while(validSamples < NUM_SAMPLES) {
    digitalWrite(trigPin, LOW);
    delayMicroseconds(2);
    digitalWrite(trigPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(trigPin, LOW);
    
    long duration = pulseIn(echoPin, HIGH, 30000);
    int distance = duration * 0.034 / 2;
    
    if(distance > 3 && distance < 300) {
      sumDistance += distance;
      validSamples++;
    }
    delay(10);
  }
  
  int avgDistance = sumDistance / validSamples;
  Serial.print("Average distance[cm] = ");
  Serial.println(avgDistance);
  return avgDistance;
}

bool isAtEdge(int trigPin, int echoPin) {
  int distance = getDistance(trigPin, echoPin);
  return distance < 10;
}

int readWaterSensor() {
  digitalWrite(WATER_SENSOR_POWER, HIGH);
  delay(10);
  int val = analogRead(WATER_SENSOR_PIN);
  digitalWrite(WATER_SENSOR_POWER, LOW);
  return val;
}

bool hasWater() {
  int waterLevel = readWaterSensor();
  Serial.print("Water level: ");
  Serial.println(waterLevel);
  return waterLevel >= LOW_WATER_THRESHOLD;
}
