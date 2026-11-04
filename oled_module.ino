/*
 * oled_module.ino - SH1106 OLED Display Functions
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include "config.h"

Adafruit_SH1106G display(128, 64, &Wire, -1);
int animationStep = 0;
unsigned long lastAnimation = 0;
extern float systemPricePerLiter;
extern String systemCurrency;

bool initOLED() {
  Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
  if (!display.begin(OLED_ADDRESS, true)) {
    Serial.println("[OLED] Not found");
    return false;
  }
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.display();
  Serial.println("[OLED] Initialized");
  return true;
}

void showWaitingScreen() {
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, SH110X_WHITE);
  display.setTextSize(2);
  display.setCursor(20, 18);
  display.print("TAP");
  display.setCursor(20, 40);
  display.print("CARD");
  display.display();
}

void showCardDetected() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(15, 20);
  display.print("CARD");
  display.setCursor(15, 42);
  display.print("READING");
  display.display();
}

void showValidCard(String uid, float balance) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("✓ AUTHORIZED");
  display.drawLine(0, 10, 128, 10, SH110X_WHITE);
  display.setCursor(0, 18);
  display.print("Balance: ");
  display.print(balance, 0);
  display.print(" RWF");
  display.setCursor(0, 55);
  display.print("Tap to start");
  display.display();
  
  Serial.print("[OLED] Displaying balance: ");
  Serial.print(balance);
  Serial.println(" RWF");
}

void showInvalidCard() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(15, 25);
  display.print("INVALID");
  display.display();
}

void showWaterFlowing(float liters, float balance) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("💧 WATER FLOWING");
  display.setCursor(0, 20);
  display.print("Used: ");
  display.print(liters, 2);
  display.print(" L");
  display.setCursor(0, 35);
  display.print("Remaining: ");
  display.print(balance, 0);
  display.print(" RWF");
  
  // Progress bar (max 5 liters per session)
  float percent = liters / 5.0;
  if (percent > 1.0) percent = 1.0;
  display.drawRect(0, 50, 128, 8, SH110X_WHITE);
  display.fillRect(0, 50, 128 * percent, 8, SH110X_WHITE);
  
  display.display();
}

void showLowBalance(float balance) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 25);
  display.print("LOW BALANCE");
  display.setCursor(25, 40);
  display.print(balance, 0);
  display.print(" RWF left");
  display.display();
}

void showError(String message) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(20, 30);
  display.print(message);
  display.display();
}