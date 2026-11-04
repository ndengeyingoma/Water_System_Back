
#include "config.h"

// Reference to system setting from Main.ino (fetched from cloud)
extern int systemMaxFlowTime;

#define RELAY_ON   HIGH
#define RELAY_OFF  LOW

bool valveOpen = false;
unsigned long valveOpenTime = 0;

void initRelay() {
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, RELAY_OFF);
  valveOpen = false;
  Serial.println("[RELAY] Initialized - Valve CLOSED");
}

void openValve() {
  if (!valveOpen) {
    digitalWrite(RELAY_PIN, RELAY_ON);
    valveOpen = true;
    valveOpenTime = millis();
    Serial.println("[VALVE] >>> OPENED <<<");
    Serial.println("[VALVE] You should hear a CLICK from relay");
  } else {
    Serial.println("[VALVE] Already open - ignoring");
  }
}

void closeValve() {
  if (valveOpen) {
    digitalWrite(RELAY_PIN, RELAY_OFF);
    valveOpen = false;
    Serial.println("[VALVE] >>> CLOSED <<<");
  }
}

bool isValveOpen() {
  return valveOpen;
}

void checkValveTimeout() {
  // Safety: Auto-close valve after systemMaxFlowTime milliseconds
  // Default is 300000ms (5 minutes) if cloud fetch fails
  if (valveOpen && (millis() - valveOpenTime > systemMaxFlowTime)) {
    Serial.println("[SAFETY] Valve timeout - AUTO CLOSING");
    closeValve();
  }
}