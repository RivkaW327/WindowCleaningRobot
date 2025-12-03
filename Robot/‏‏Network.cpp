#include "Network.h"
#include "Config.h"
#include "Magnets.h"
#include "Motors.h"

bool robotOn = false;
bool cleaningInProgress = false;
bool shouldStopWebSocket = false;

WebServer server(80);
WebSocketsServer* webSocket = nullptr;

void onWebSocketEvent(uint8_t client_num, WStype_t type, uint8_t* payload, size_t length) {
  if (type == WStype_CONNECTED) {
    Serial.printf("WebSocket client %u connected\n", client_num);
  } else if (type == WStype_DISCONNECTED) {
    Serial.printf("WebSocket client %u disconnected\n", client_num);
  }
}

void startWebSocket() {
  if (!webSocket) {
    webSocket = new WebSocketsServer(81);
    webSocket->begin();
    webSocket->onEvent(onWebSocketEvent);
    Serial.println("WebSocket started");
  }
}

void stopWebSocket() {
  if (webSocket) {
    webSocket->close();
    delete webSocket;
    webSocket = nullptr;
    Serial.println("WebSocket stopped");
  }
}

void sendFillWaterMessage() {
  if (webSocket) {
    webSocket->broadcastTXT("fill_water_tank");
    Serial.println("Sent: fill water");
  }
}

void handleOptions() {
  server.sendHeader("Access-Control-Allow-Origin", "*");
  server.sendHeader("Access-Control-Allow-Methods", "POST, OPTIONS");
  server.sendHeader("Access-Control-Allow-Headers", "Content-Type");
  server.send(204);
}

void handleTurnOn() {
  if (!robotOn) {
    robotOn = true;
    startWebSocket();
    server.send(200, "application/json", "{\"message\":\"Robot ON\"}");
    Serial.println("Robot ON");
  } else {
    server.send(200, "application/json", "{\"message\":\"Already ON\"}");
  }
}

void handleTurnOff() {
  if (robotOn) {
    robotOn = false;
    cleaningInProgress = false;
    shouldStopWebSocket = true;
    turnMagnetOff();
    stopMotors();
    server.send(200, "application/json", "{\"message\":\"Robot OFF\"}");
    Serial.println("Robot OFF");
  } else {
    server.send(200, "application/json", "{\"message\":\"Already OFF\"}");
  }
}

void initNetwork() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/turnOn", HTTP_POST, handleTurnOn);
  server.on("/turnOn", HTTP_OPTIONS, handleOptions);
  server.on("/turnOff", HTTP_POST, handleTurnOff);
  server.on("/turnOff", HTTP_OPTIONS, handleOptions);
  server.begin();
  Serial.println("HTTP server started");
}

void handleNetworkTasks() {
  server.handleClient();

  if (shouldStopWebSocket) {
    stopWebSocket();
    shouldStopWebSocket = false;
  }

  if (webSocket != nullptr) {
    webSocket->loop();
  }
}
