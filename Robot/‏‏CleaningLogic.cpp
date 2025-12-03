#include "CleaningLogic.h"
#include "Config.h"
#include "Sensors.h"
#include "Motors.h"
#include "Magnets.h"
#include "Pump.h"
#include "Network.h"

Direction currentDirection = DIR_RIGHT;
bool hasReversedOnce = false;

bool initializeMagnets() {
  Serial.println("Step 1: Activating magnets");
  turnMagnetOn();
  delay(500);
  return true;
}

bool checkWaterLevel() {
  Serial.println("Step 2-3: Checking water");
  
  if (!hasWater()) {
    Serial.println("LOW WATER!");
    sendFillWaterMessage();
    return false;
  }
  
  Serial.println("Water OK");
  return true;
}

void activateWaterPump() {
  Serial.println("Step 4: Pump ON");
  runWaterPump(60000);
}

void cleanInPlace() {
  Serial.println("Step 5: Clean in place");
  rotateInPlace();
}

bool navigateAndClean() {
  Serial.println("Step 6: Checking edges");
  
  bool leftEdge = isAtEdge(TRIG_PIN1, ECHO_PIN1);
  bool rightEdge = isAtEdge(TRIG_PIN2, ECHO_PIN2);
  
  if (leftEdge || rightEdge) {
    Serial.println("Step 7: Edge detected");
    
    if (hasReversedOnce) {
      Serial.println("Step 8: Rotating 90°");
      rotate90Degrees();
      hasReversedOnce = false;
      
      delay(500);
      
      bool leftAfter = isAtEdge(TRIG_PIN1, ECHO_PIN1);
      bool rightAfter = isAtEdge(TRIG_PIN2, ECHO_PIN2);
      
      if (leftAfter || rightAfter) {
        Serial.println("Step 11: FINISHED!");
        return true;
      } else {
        Serial.println("Step 12: Continue opposite");
        if (leftAfter) {
          currentDirection = DIR_RIGHT;
          moveRight();
        } else {
          currentDirection = DIR_LEFT;
          moveLeft();
        }
      }
    } else {
      Serial.println("Step 9: First reversal");
      if (leftEdge) {
        currentDirection = DIR_RIGHT;
        moveRight();
      } else {
        currentDirection = DIR_LEFT;
        moveLeft();
      }
      hasReversedOnce = true;
    }
  } else {
    Serial.println("Step 12: Continue direction");
    if (currentDirection == DIR_RIGHT) {
      moveRight();
    } else {
      moveLeft();
    }
  }
  
  return false;
}

void performWindowCleaning() {
  if (!robotOn || cleaningInProgress) {
    return;
  }
  
  cleaningInProgress = true;
  Serial.println("=== START CLEANING ===");
  
  if (!initializeMagnets()) {
    cleaningInProgress = false;
    return;
  }
  
  if (!checkWaterLevel()) {
    cleaningInProgress = false;
    stopMotors();
    return;
  }
  
  activateWaterPump();
  cleanInPlace();
  
  bool isFinished = navigateAndClean();
  
  if (isFinished) {
    Serial.println("=== COMPLETE ===");
    if (webSocket) {
      webSocket->broadcastTXT("cleaning_complete");
    }
  }
  
  cleaningInProgress = false;
}
