/*
 * rfid_module.ino - PN532 RFID Reader Functions (SPI Mode)
 */

#include <SPI.h>
#include <Adafruit_PN532.h>
#include "config.h"

// SPI pins for PN532 (using ESP32 default SPI pins)
#define PN532_SCK  (18)
#define PN532_MISO (19)
#define PN532_MOSI (23)
#define PN532_CS   (RFID_SS_PIN)   // GPIO5

// Create PN532 object in SPI mode
Adafruit_PN532 nfc(PN532_SCK, PN532_MISO, PN532_MOSI, PN532_CS);

bool cardPresent = false;

// ==================== INITIALIZATION ====================
void initRFID() {
  // Initialize SPI
  SPI.begin(PN532_SCK, PN532_MISO, PN532_MOSI, PN532_CS);
  
  // Initialize PN532
  nfc.begin();
  delay(100);
  
  uint32_t versiondata = nfc.getFirmwareVersion();
  if (!versiondata) {
    Serial.println("[RFID] PN532 not found! Check wiring (SPI mode)");
    Serial.println("[RFID] DIP switches: Switch 1=ON, Switch 2=OFF");
    return;
  }
  
  // Display firmware version
  Serial.print("[RFID] Found chip PN5");
  Serial.println((versiondata >> 24) & 0xFF, HEX);
  Serial.print("[RFID] Firmware ver: ");
  Serial.print((versiondata >> 16) & 0xFF, DEC);
  Serial.print('.');
  Serial.println((versiondata >> 8) & 0xFF, DEC);
  
  // Configure board to read RFID tags
  nfc.SAMConfig();
  
  Serial.println("[RFID] PN532 initialized in SPI mode");
}

// ==================== CARD DETECTION ====================
bool checkRFID() {
  uint8_t success;
  uint8_t uid[] = { 0, 0, 0, 0, 0, 0, 0 };
  uint8_t uidLength;
  
  // Wait for an ISO14443A type cards (MIFARE, etc.)
  success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 100);
  
  if (success) {
    cardPresent = true;
    return true;
  }
  
  cardPresent = false;
  return false;
}

String readRFIDCard() {
  if (!cardPresent) {
    return "";
  }
  
  uint8_t uid[] = { 0, 0, 0, 0, 0, 0, 0 };
  uint8_t uidLength;
  uint8_t success;
  
  success = nfc.readPassiveTargetID(PN532_MIFARE_ISO14443A, uid, &uidLength, 100);
  
  if (!success) {
    return "";
  }
  
  // Build UID string (PN532 returns 4 or 7 bytes)
  String uidStr = "";
  for (uint8_t i = 0; i < uidLength; i++) {
    if (uid[i] < 0x10) {
      uidStr += "0";
    }
    uidStr += String(uid[i], HEX);
    if (i < uidLength - 1) {
      uidStr += ":";
    }
  }
  uidStr.toUpperCase();
  
  return uidStr;
}

void haltRFID() {
  // PN532 automatically goes to idle after read
  cardPresent = false;
}