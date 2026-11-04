/*
 * water_flow_logic.ino - Water Flow Control Logic
 */

// ==================== START WATER FLOW ====================
void startWaterFlow() {
  Serial.println("[FLOW] Starting water flow...");
  openValve();
  resetFlowMeasurement();
  currentState = STATE_WATER_FLOWING;
  indicateWaterFlowing();
  haltRFID();
  stateStartTime = millis();
}

// ==================== UPDATE WATER FLOW (Real-time) ====================
void updateWaterFlow() {
  measureFlow();
  
  float liters = getTotalLiters();
  float cost = liters * systemPricePerLiter;
  float remaining = getUserBalance() - cost;
  
  // Update OLED display
  showWaterFlowing(liters, remaining);
  
  // Check if balance depleted
  if (remaining <= 0) {
    Serial.println("[BALANCE] Balance depleted");
    stopWaterFlow();
    showLowBalance(0);
    indicateLowBalance();
    delay(2000);
    logoutUser();
    currentState = STATE_WAITING;
    showWaitingScreen();
    turnOffAllLEDs();
  }
}

// ==================== STOP WATER FLOW ====================
void stopWaterFlow() {
  // Calculate final usage
  float liters = getTotalLiters();
  float cost = liters * systemPricePerLiter;
  
  Serial.println("────────────────────────────────────────");
  Serial.print("[FLOW] Water used: ");
  Serial.print(liters, 2);
  Serial.print(" L, Cost: ");
  Serial.print(cost, 2);
  Serial.println(" RWF");
  
  // Deduct from balance (function from user_module.ino)
  updateUserBalance(cost);
  
  Serial.print("[BALANCE] New balance: ");
  Serial.print(getUserBalance(), 2);
  Serial.println(" RWF");
  Serial.println("────────────────────────────────────────");
  
  // Send to cloud database
  if (isWiFiConnected()) {
    sendTransactionToXAMPP(getCurrentUserUID(), liters, cost, getUserBalance());
  }
  
  // Close valve
  closeValve();
  
  // Show final balance
  showValidCard(getCurrentUserUID(), getUserBalance());
  delay(3000);
  
  // Return to waiting
  logoutUser();
  currentState = STATE_WAITING;
  showWaitingScreen();
  turnOffAllLEDs();
}