#include Config.h
#include Sensors.h
#include Motors.h
#include Magnets.h
#include Pump.h
#include Network.h
#include CleaningLogic.h

void setup() {
  Serial.begin(115200);
  Serial.println(Window Cleaning Robot Initializing...);

  initSensors();
  initMotors();
  initPump();
  initNetwork();
  
  Serial.println(Initialization complete!);
}

void loop() {
  handleNetworkTasks();

  if (robotOn && !cleaningInProgress) {
    performWindowCleaning();
  }
  
  delay(100);
}
