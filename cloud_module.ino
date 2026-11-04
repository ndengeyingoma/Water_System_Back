/*
 * cloud_module.ino - XAMPP MySQL Database Connection
 */

#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "config.h"

String deviceID = "";
extern float systemPricePerLiter;
extern float systemMinBalanceAlert;
extern int systemMaxFlowTime;
extern float systemDefaultBalance;
extern String systemCurrency;

void initCloud() {
  deviceID = WiFi.macAddress();
  deviceID.replace(":", "");
  Serial.print("[CLOUD] Device ID: ");
  Serial.println(deviceID);
  Serial.print("[CLOUD] Server URL: ");
  Serial.println(SERVER_URL);
}

// Fetch system settings from cloud database
bool fetchSystemSettings() {
  if (!isWiFiConnected()) {
    Serial.println("[CLOUD] No WiFi - using fallback settings");
    return false;
  }
  
  HTTPClient http;
  String url = SERVER_URL + "get-settings.php";
  
  Serial.print("[CLOUD] Fetching settings from: ");
  Serial.println(url);
  
  http.begin(url);
  int httpCode = http.GET();
  
  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    Serial.print("[CLOUD] Settings response: ");
    Serial.println(payload);
    
    StaticJsonDocument<512> doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error && doc["status"] == "success") {
      JsonObject data = doc["data"];
      
      systemPricePerLiter = data["price_per_liter"] | FALLBACK_PRICE_PER_LITER;
      systemMinBalanceAlert = data["low_balance_threshold"] | FALLBACK_MIN_BALANCE_ALERT;
      systemMaxFlowTime = (data["max_flow_time"] | 300) * 1000;
      systemDefaultBalance = data["default_balance"] | FALLBACK_DEFAULT_BALANCE;
      systemCurrency = data["currency"] | "RWF";
      
      Serial.println("[CLOUD] ✅ Settings updated from cloud:");
      Serial.print("  Price per liter: ");
      Serial.print(systemPricePerLiter);
      Serial.println(" RWF");
      Serial.print("  Default balance: ");
      Serial.print(systemDefaultBalance);
      Serial.println(" RWF");
      Serial.print("  Low balance alert: ");
      Serial.print(systemMinBalanceAlert);
      Serial.println(" RWF");
      
      http.end();
      return true;
    }
  } else {
    Serial.print("[CLOUD] HTTP Error: ");
    Serial.println(httpCode);
  }
  
  http.end();
  
  // Use fallback settings
  systemPricePerLiter = FALLBACK_PRICE_PER_LITER;
  systemMinBalanceAlert = FALLBACK_MIN_BALANCE_ALERT;
  systemMaxFlowTime = FALLBACK_MAX_FLOW_TIME;
  systemDefaultBalance = FALLBACK_DEFAULT_BALANCE;
  systemCurrency = "RWF";
  
  Serial.println("[CLOUD] Using fallback settings");
  return false;
}

// Get user balance from XAMPP database
float getUserBalanceFromXAMPP(String uid) {
  if (!isWiFiConnected()) {
    Serial.println("[CLOUD] No WiFi - cannot fetch balance");
    return -1;
  }
  String cleanUID = uid;
  cleanUID.replace(":","");

  HTTPClient http;
  String url = SERVER_URL + "get-balance.php?uid=" + cleanUID;
  
  Serial.print("[CLOUD] Fetching balance from: ");
  Serial.println(url);
  
  http.begin(url);
  int httpCode = http.GET();
  
  Serial.print("[CLOUD] HTTP Response: ");
  Serial.println(httpCode);
  
  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    Serial.print("[CLOUD] Response: ");
    Serial.println(payload);
    
    StaticJsonDocument<256> doc;
    DeserializationError error = deserializeJson(doc, payload);
    
    if (!error) {
      String status = doc["status"];
      
      if (status == "success") {
        float balance = doc["data"]["balance"];
        Serial.print("[CLOUD] ✅ Balance from database: ");
        Serial.print(balance);
        Serial.println(" RWF");
        http.end();
        return balance;
      } else {
        Serial.print("[CLOUD] User not found: ");
        Serial.println(doc["message"].as<String>());
      }
    }
  } else {
    Serial.print("[CLOUD] HTTP Error: ");
    Serial.println(httpCode);
  }
  
  http.end();
  return -1;
}

// Send transaction to XAMPP database
bool sendTransactionToXAMPP(String uid, float liters, float cost, float newBalance) {
  if (!isWiFiConnected()) {
    Serial.println("[CLOUD] No WiFi - transaction saved locally only");
    return false;
  }
  
  HTTPClient http;
  String url = SERVER_URL + "post-transaction.php";
  
  Serial.print("[CLOUD] Sending transaction to: ");
  Serial.println(url);
  
  http.begin(url);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  
  String postData = "uid=" + uid +
                    "&liters=" + String(liters, 2) +
                    "&cost=" + String(cost, 2) +
                    "&balance_after=" + String(newBalance, 2) +
                    "&device_id=" + deviceID;
  
  Serial.print("[CLOUD] POST Data: ");
  Serial.println(postData);
  
  int httpCode = http.POST(postData);
  
  Serial.print("[CLOUD] HTTP Response: ");
  Serial.println(httpCode);
  
  if (httpCode == HTTP_CODE_OK) {
    String response = http.getString();
    Serial.print("[CLOUD] Response: ");
    Serial.println(response);
    http.end();
    return true;
  }
  
  http.end();
  return false;
}

// Create new user in XAMPP database
bool createUserInXAMPP(String uid, String name, float initialBalance) {
  if (!isWiFiConnected()) {
    Serial.println("[CLOUD] No WiFi - cannot create user");
    return false;
  }
  
  HTTPClient http;
  String url = SERVER_URL + "create-user.php";
  
  http.begin(url);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  
  String postData = "uid=" + uid + "&name=" + name + "&balance=" + String(initialBalance, 2);
  
  int httpCode = http.POST(postData);
  
  if (httpCode == HTTP_CODE_OK) {
    String response = http.getString();
    Serial.print("[CLOUD] Create user response: ");
    Serial.println(response);
    http.end();
    return true;
  }
  
  http.end();
  return false;
}