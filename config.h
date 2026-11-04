
#ifndef CONFIG_H
#define CONFIG_H
#define PULSES_PER_LITER  450 
#include <Arduino.h>

// ==================== PIN DEFINITIONS ====================
// PN532 RFID (SPI Mode)
#define RFID_SS_PIN      5
#define RFID_RST_PIN     4
// SPI default pins: SCK=18, MISO=19, MOSI=23

// I2C Pins (for OLED only)
#define I2C_SDA_PIN      21
#define I2C_SCL_PIN      22
#define OLED_ADDRESS     0x3C

// Water Flow Sensor
#define FLOW_SENSOR_PIN  34

// Relay Control
#define RELAY_PIN        26

// Buzzer
#define BUZZER_PIN       25

// ==================== FLOW SENSOR CALIBRATION ====================
#define PULSES_PER_LITER  450

// ==================== FALLBACK SETTINGS (if cloud unreachable) ====================
#define FALLBACK_PRICE_PER_LITER     1.0
#define FALLBACK_MIN_BALANCE_ALERT   500.0
#define FALLBACK_MAX_FLOW_TIME       300000  // 5 minutes
#define FALLBACK_DEFAULT_BALANCE     2000.0

// ==================== WIFI SETTINGS ====================
const char* WIFI_SSID = "Joshy";
const char* WIFI_PASSWORD = "123456789";

// ==================== XAMPP SERVER ====================
const char* SERVER_IP = "192.168.137.1";
const int SERVER_PORT = 80;
const char* API_PATH = "/water_api/";

// Complete API URL
String SERVER_URL = String("http://") + SERVER_IP + API_PATH;

// ==================== AUTHORIZED CARDS ====================
#define NUM_AUTHORIZED_CARDS  2

const String AUTHORIZED_CARDS[] = {
  "D5EB0807",
  "5A450A07",
};

const String CARD_NAMES[] = {
  "Joseph Munyakazi",
  "John RW",
};

#endif