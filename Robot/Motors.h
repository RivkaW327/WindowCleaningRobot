#ifndef MOTORS_H
#define MOTORS_H

#include <Arduino.h>

void initMotors();
void stopMotors();
void moveRight();
void moveLeft();
void rotateInPlace();
void rotate90Degrees();

#endif
