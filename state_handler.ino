/*
 * state_handler.ino - System State Machine Handlers
 */

// ==================== STATE_WAITING ====================
void handleWaitingState() {
  if (millis() - lastDisplayUpdate > 500) {
    lastDisplayUpdate = millis();
    showWaitingScreen();
  }
  
  if (checkRFID()) {
    currentState = STATE_AUTHENTICATING;
    stateStartTime = millis();
    showCardDetected();
    indicateProcessing();
  }
}

// ==================== STATE_AUTHENTICATING ====================
void handleAuthenticatingState() {
  String uid = readRFIDCard();
  
  if (uid.length() > 0) {
    // Remove colons from UID to match database format
    uid.replace(":", "");
    
    Serial.println("========================================");
    Serial.print("[RFID] Card detected: ");
    Serial.println(uid);
    
    if (authenticateUser(uid)) {
      Serial.print("[AUTH] User authenticated! Balance: ");
      Serial.print(getUserBalance());
      Serial.println(" RWF");
      
      showValidCard(uid, getUserBalance());
      indicateCardValid();
      
      // Move to VALID_USER state (waiting for second tap)
      currentState = STATE_VALID_USER;
      stateStartTime = millis();
      
    } else {
      Serial.println("[AUTH] Invalid card rejected");
      showInvalidCard();
      indicateCardInvalid();
      currentState = STATE_ERROR;
      stateStartTime = millis();
    }
    
    haltRFID();
    
  } else if (millis() - stateStartTime > 5000) {
    Serial.println("[RFID] Authentication timeout");
    currentState = STATE_WAITING;
    showWaitingScreen();
    turnOffAllLEDs();
  }
}

// ==================== STATE_VALID_USER ====================
void handleValidUserState() {
  // Check if user has sufficient balance
  if (!hasSufficientBalance(systemPricePerLiter * 0.1)) {
    Serial.println("[BALANCE] Insufficient balance");
    showLowBalance(getUserBalance());
    indicateLowBalance();
    delay(3000);
    logoutUser();
    currentState = STATE_WAITING;
    showWaitingScreen();
    turnOffAllLEDs();
    return;
  }
  
  // Check for low balance warning
  if (isBalanceLow() && (millis() - stateStartTime > 2000)) {
    showLowBalance(getUserBalance());
    indicateLowBalance();
  }
  
  // Check for SECOND TAP to start water flow
  if (checkRFID()) {
    String uid = readRFIDCard();
    uid.replace(":", "");  // Remove colons
    
    if (uid.length() > 0 && uid == getCurrentUserUID()) {
      Serial.println("✅✅✅ SECOND TAP DETECTED! OPENING VALVE! ✅✅✅");
      startWaterFlow();  // Function from water_flow_logic.ino
      return;
    }
    haltRFID();
  }
  
  // Timeout after 10 seconds
  if (millis() - stateStartTime > 10000) {
    Serial.println("[AUTH] User session timeout");
    logoutUser();
    currentState = STATE_WAITING;
    showWaitingScreen();
    turnOffAllLEDs();
  }
  
  delay(50);
}

// ==================== STATE_WATER_FLOWING ====================
void handleWaterFlowingState() {
  // Measure and update flow
  updateWaterFlow();  // Function from water_flow_logic.ino
  
  // Check for THIRD TAP to stop
  if (checkRFID()) {
    String uid = readRFIDCard();
    uid.replace(":", "");
    
    if (uid.length() > 0 && uid == getCurrentUserUID()) {
      Serial.println("✅✅✅ THIRD TAP DETECTED! CLOSING VALVE! ✅✅✅");
      stopWaterFlow();  // Function from water_flow_logic.ino
      return;
    }
    haltRFID();
  }
  
  // Check if valve timed out
  if (!isValveOpen()) {
    stopWaterFlow();
  }
}

// ==================== STATE_ERROR ====================
void handleErrorState() {
  if (millis() - stateStartTime > 3000) {
    currentState = STATE_WAITING;
    showWaitingScreen();
    turnOffAllLEDs();
  }
}