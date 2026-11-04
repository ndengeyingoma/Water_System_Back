/*
 * user_module.ino - User Management Functions
 */

#include <Preferences.h>
#include "config.h"

Preferences preferences;
extern String currentUserUID;
extern float currentUserBalance;
extern bool userAuthenticated;
extern float systemDefaultBalance;
extern float systemMinBalanceAlert;
extern String systemCurrency;

void initUserStorage() {
  preferences.begin("water-users", false);
  Serial.println("[USER] Storage initialized");
}

bool authenticateUser(String uid) {
  // CRITICAL FIX: Remove colons from UID to match database format
  String cleanUID = uid;
  cleanUID.replace(":", "");
  
  Serial.print("[USER] Original UID: ");
  Serial.println(uid);
  Serial.print("[USER] Cleaned UID (for database): ");
  Serial.println(cleanUID);
  
  String key = "balance_" + cleanUID;
  
  // STEP 1: Check local storage first
  if (preferences.isKey(key.c_str())) {
    currentUserBalance = preferences.getFloat(key.c_str(), 0.0);
    currentUserUID = cleanUID;
    userAuthenticated = true;
    Serial.print("[USER] ✅ Found in LOCAL storage. Balance: ");
    Serial.print(currentUserBalance);
    Serial.println(" RWF");
    return true;
  }
  
  Serial.println("[USER] Not in local storage, checking cloud...");
  
  // STEP 2: Try to fetch from cloud database (using cleaned UID)
  if (isWiFiConnected()) {
    float cloudBalance = getUserBalanceFromXAMPP(cleanUID);
    
    if (cloudBalance >= 0) {
      currentUserBalance = cloudBalance;
      currentUserUID = cleanUID;
      userAuthenticated = true;
      
      // Save to local for next time
      preferences.putFloat(key.c_str(), cloudBalance);
      
      Serial.print("[USER] ✅ Found in CLOUD. Balance: ");
      Serial.print(currentUserBalance);
      Serial.println(" RWF");
      return true;
    } else {
      Serial.println("[USER] User not found in cloud database");
    }
  } else {
    Serial.println("[USER] No WiFi - cannot check cloud");
  }
  
  // STEP 3: New user - check if authorized (compare cleaned UID)
  for (int i = 0; i < NUM_AUTHORIZED_CARDS; i++) {
    if (cleanUID == AUTHORIZED_CARDS[i]) {
      currentUserBalance = systemDefaultBalance;
      currentUserUID = cleanUID;
      userAuthenticated = true;
      
      // Save locally
      preferences.putFloat(key.c_str(), systemDefaultBalance);
      
      // Create in cloud if WiFi available
      if (isWiFiConnected()) {
        createUserInXAMPP(cleanUID, CARD_NAMES[i], systemDefaultBalance);
        Serial.println("[USER] ✅ New user created in cloud");
      }
      
      Serial.print("[USER] ✅ NEW user created. Balance: ");
      Serial.print(currentUserBalance);
      Serial.println(" RWF");
      return true;
    }
  }
  
  userAuthenticated = false;
  Serial.println("[USER] ❌ Card not authorized");
  return false;
}

void updateUserBalance(float amount) {
  if (!userAuthenticated) return;
  
  float oldBalance = currentUserBalance;
  currentUserBalance -= amount;
  if (currentUserBalance < 0) currentUserBalance = 0;
  
  // Save to local storage
  preferences.putFloat(("balance_" + currentUserUID).c_str(), currentUserBalance);
  
  Serial.print("[USER] Balance updated: ");
  Serial.print(oldBalance);
  Serial.print(" → ");
  Serial.print(currentUserBalance);
  Serial.println(" RWF");
}

float getUserBalance() {
  return currentUserBalance;
}

bool hasSufficientBalance(float requiredAmount) {
  return (userAuthenticated && currentUserBalance >= requiredAmount);
}

bool isBalanceLow() {
  return (userAuthenticated && currentUserBalance < systemMinBalanceAlert);
}

void logoutUser() {
  userAuthenticated = false;
  currentUserUID = "";
  currentUserBalance = 0.0;
  Serial.println("[USER] Logged out");
}

String getUserInfo() {
  if (!userAuthenticated) return "No user";
  return String(currentUserBalance, 0) + " " + systemCurrency;
}