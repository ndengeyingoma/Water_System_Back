#include "config.h"

void initLEDs() {
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  Serial.println("[LED] Buzzer initialized");
}

// Generate a tone at specific frequency for duration
void toneBeep(int frequency, int duration) {
  tone(BUZZER_PIN, frequency, duration);
  delay(duration);
}

// Card Valid - Single "Duu"
void indicateCardValid() {
  toneBeep(1000, 200);  // 1000Hz for 200ms
}

// Card Invalid - THREE "Duu Duu Duu"
void indicateCardInvalid() {
  for(int i = 0; i < 3; i++) {
    toneBeep(800, 200);   // 800Hz for 200ms
    delay(100);
  }
}

// Processing - Two quick "Duu Duu"
void indicateProcessing() {
  for(int i = 0; i < 2; i++) {
    toneBeep(1200, 100);
    delay(50);
  }
}

// Low Balance - TWO "Duu Duu" (slower, lower pitch)
void indicateLowBalance() {
  for(int i = 0; i < 2; i++) {
    toneBeep(600, 300);    // 600Hz for 300ms (lower, longer)
    delay(150);
  }
}

// Water Flowing - Long "Duuuuu"
void indicateWaterFlowing() {
  toneBeep(1000, 800);     // 1000Hz for 800ms
}

// WiFi Lost - Three descending "Duu Duu Duu"
void indicateWiFiLost() {
  for(int i = 0; i < 3; i++) {
    toneBeep(800 - (i * 100), 250);
    delay(100);
  }
}

void turnOffAllLEDs() {
  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
}

void updateLEDs() {
  
}