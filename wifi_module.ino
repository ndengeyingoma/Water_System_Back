#include <WiFi.h>
#include "config.h"

bool wifiConnected = false;
unsigned long lastReconnectAttempt = 0;

void initWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("[WiFi] Connecting");
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(1000);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    wifiConnected = true;
    Serial.println("\n[WiFi] Connected");
    Serial.print("[WiFi] IP: ");
    Serial.println(WiFi.localIP());
  } else {
    wifiConnected = false;
    Serial.println("\n[WiFi] Failed");
  }
}

void checkWiFiConnection() {
  if (WiFi.status() != WL_CONNECTED) {
    if (wifiConnected) wifiConnected = false;
    if (millis() - lastReconnectAttempt > 30000) {
      lastReconnectAttempt = millis();
      WiFi.reconnect();
    }
  } else if (!wifiConnected) {
    wifiConnected = true;
    Serial.println("[WiFi] Reconnected");
  }
}

bool isWiFiConnected() {
  return wifiConnected;
}