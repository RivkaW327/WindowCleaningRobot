#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

void initSensors();
int getDistance(int trigPin, int echoPin);
bool isAtEdge(int trigPin, int echoPin);
int readWaterSensor();
bool hasWater();

#endif
