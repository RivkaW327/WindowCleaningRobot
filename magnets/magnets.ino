#include <WiFi.h>
#include <WebServer.h>

#define magnet1InPin1 32
#define magnet1InPin2 33
#define magnet2InPin1 25
#define magnet2InPin2 26

// const char* ssid = "408-07 9175"; 
// const char* password = "6|Lx8962";

const char* ssid = "Shlomo10"; 
const char* password = "0533122333";


WebServer server(80);

void turnMagnetOn() {
  digitalWrite(magnet1InPin1, LOW);
  digitalWrite(magnet1InPin2, HIGH);
  digitalWrite(magnet2InPin1, LOW);
  digitalWrite(magnet2InPin2, HIGH);
  Serial.println("Magnet ON");
}

void turnMagnetOff() {
  digitalWrite(magnet1InPin1, LOW);
  digitalWrite(magnet1InPin2, LOW);
  digitalWrite(magnet2InPin1, LOW);
  digitalWrite(magnet2InPin2, LOW);
  Serial.println("Magnet OFF");
}

void handleTurnMagnetOn() {
  turnMagnetOn();
  server.send(200, "text/plain", "Magnet turned ON");
}

void handleTurnMagnetOff() {
  turnMagnetOff();
  server.send(200, "text/plain", "Magnet turned OFF");
}

void setup() {
  Serial.begin(115200);

  pinMode(magnet1InPin1, OUTPUT);
  pinMode(magnet1InPin2, OUTPUT);
  pinMode(magnet2InPin1, OUTPUT);
  pinMode(magnet2InPin2, OUTPUT);

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("Connected to WiFi");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  server.on("/turnMagnetOn", HTTP_GET, handleTurnMagnetOn);
  server.on("/turnMagnetOff", HTTP_GET, handleTurnMagnetOff);
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}
