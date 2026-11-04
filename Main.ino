
#include "config.h"

// Include library headers
#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>

// System State
enum SystemState {
  STATE_WAITING,
  STATE_AUTHENTICATING,
  STATE_VALID_USER,
  STATE_WATER_FLOWING,
  STATE_ERROR
};

SystemState currentState = STATE_WAITING;
unsigned long stateStartTime = 0;
unsigned long lastDisplayUpdate = 0;

// User variables
String currentUserUID = "";
float currentUserBalance = 0.0;
bool userAuthenticated = false;

// System settings from cloud
float systemPricePerLiter = 1.0;
float systemMinBalanceAlert = 500.0;
int systemMaxFlowTime = 300000;  // milliseconds
float systemDefaultBalance = 2000.0;
String systemCurrency = "RWF";

//Setup
void setup() {
  Serial.begin(115200);
  Serial.println("\n\n╔══════════════════════════════════════════╗");
  Serial.println("║   IoT-RFID Prepaid Water System v1.0   ║");
  Serial.println("║   Currency: RWF (1 RWF per liter)       ║");
  Serial.println("║         Initializing System...          ║");
  Serial.println("╚══════════════════════════════════════════╝\n");
  
  // Initialize all modules
  initLEDs();
  indicateProcessing();
  
  // Initialize I2C for OLED
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  delay(100);
  
  if (!initOLED()) {
    Serial.println("[WARNING] OLED display not found");
  }
  
  initRFID();
  initFlowSensor();
  initRelay();
  initWiFi();
  
  // Fetch system settings from cloud
  if (isWiFiConnected()) {
    fetchSystemSettings();
  }
  
  initCloud();
  initUserStorage();
  
  // Show ready screen
  turnOffAllLEDs();
  showWaitingScreen();
  
  Serial.println("\n SYSTEM READY");
  Serial.println("────────────────────────────────────────");
  Serial.print("Price per liter: ");
  Serial.print(systemPricePerLiter);
  Serial.println(" RWF");
  Serial.println("Tap RFID card to begin");
  Serial.println("────────────────────────────────────────\n");
  
  stateStartTime = millis();
}

// Main loop
void loop() {
  // Update non-blocking modules
  checkWiFiConnection();
  updateLEDs();
  checkValveTimeout();
  
  // Handle system states (functions from state_handler.ino)
  switch (currentState) {
    case STATE_WAITING:
      handleWaitingState();
      break;
    case STATE_AUTHENTICATING:
      handleAuthenticatingState();
      break;
    case STATE_VALID_USER:
      handleValidUserState();
      break;
    case STATE_WATER_FLOWING:
      handleWaterFlowingState();
      break;
    case STATE_ERROR:
      handleErrorState();
      break;
  }
  
  delay(10);
}

// get function
String getCurrentUserUID() {
  return currentUserUID;
}

float getSystemPrice() {
  return systemPricePerLiter;
}

int getSystemMaxFlowTime() {
  return systemMaxFlowTime;
}