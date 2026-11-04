/*
 * flow_sensor_module.ino - Water Flow Sensor Functions
 */

#include "config.h"

volatile int flowPulseCount = 0;
float totalLiters = 0.0;
unsigned long lastFlowCheck = 0;
bool flowDetected = false;

void IRAM_ATTR flowPulseCounter() {
  flowPulseCount++;
  flowDetected = true;
}

void initFlowSensor() {
  pinMode(FLOW_SENSOR_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), flowPulseCounter, RISING);
  lastFlowCheck = millis();
  Serial.println("[FLOW] Sensor initialized - waiting for water flow");
}

void measureFlow() {
  if (millis() - lastFlowCheck < 1000) return;
  
  // Detach interrupt during calculation
  detachInterrupt(FLOW_SENSOR_PIN);
  
  // Calculate liters per second (450 pulses = 1 liter)
  float litersPerSecond = flowPulseCount / (float)PULSES_PER_LITER;
  totalLiters += litersPerSecond;
  
  if (flowPulseCount > 0) {
    Serial.print("[FLOW] Pulses: ");
    Serial.print(flowPulseCount);
    Serial.print(" | Flow rate: ");
    Serial.print(litersPerSecond * 60, 2);
    Serial.print(" L/min | Total: ");
    Serial.print(totalLiters, 2);
    Serial.println(" L");
  }
  
  // Reset counter
  flowPulseCount = 0;
  lastFlowCheck = millis();
  
  // Re-attach interrupt
  attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), flowPulseCounter, RISING);
}

float getTotalLiters() {
  return totalLiters;
}

void resetFlowMeasurement() {
  detachInterrupt(FLOW_SENSOR_PIN);
  flowPulseCount = 0;
  totalLiters = 0.0;
  lastFlowCheck = millis();
  attachInterrupt(digitalPinToInterrupt(FLOW_SENSOR_PIN), flowPulseCounter, RISING);
  Serial.println("[FLOW] Measurement reset");
}