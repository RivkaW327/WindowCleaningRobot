#ifndef CONFIG_H
#define CONFIG_H

#include <WiFi.h>
#include <WebServer.h>
#include <WebSocketsServer.h>

// ========== PIN DEFINITIONS ==========
#define TRIG_PIN1 27 
#define ECHO_PIN1 12
#define TRIG_PIN2 14
#define ECHO_PIN2 35

#define WATER_SENSOR_POWER 4
#define WATER_SENSOR_PIN 34
#define LOW_WATER_THRESHOLD 100

#define MOTOR1_IN1 32
#define MOTOR1_IN2 33
#define MOTOR2_IN1 25
#define MOTOR2_IN2 26

#define PUMP_PIN1 18
#define PUMP_PIN2 19

// ========== WIFI CONFIG ==========
const char* ssid = "Shlomo10"; 
const char* password = "0533122333";
const char* magnetControllerIP = "192.168.137.102";

// ========== GLOBAL STATE ==========
extern bool robotOn;
extern bool cleaningInProgress;
extern bool shouldStopWebSocket;

extern WebServer server;
extern WebSocketsServer* webSocket;

// ========== ENUMS ==========
enum Direction {
  DIR_RIGHT,
  DIR_LEFT,
  DIR_UNKNOWN
};

extern Direction currentDirection;
extern bool hasReversedOnce;

#endif
