#include "inputs.h"
#include <WiFi.h>

void handleMenuInputs() {
  static unsigned long lastDebounceTime = 0;
  if (millis() - lastDebounceTime < 180) return; 

  if (digitalRead(PIN_BTN_UP) == LOW) {
    currentMenuSelection--;
    if (currentMenuSelection < 0) currentMenuSelection = totalDiscoveredNetworks - 1;
    lastActivityTime = millis(); 
    lastDebounceTime = millis();
  }
  
  if (digitalRead(PIN_BTN_DOWN) == LOW) {
    currentMenuSelection++;
    if (currentMenuSelection >= totalDiscoveredNetworks) currentMenuSelection = 0;
    lastActivityTime = millis(); 
    lastDebounceTime = millis();
  }
  
  if (digitalRead(PIN_BTN_ENTER) == LOW) {
    analyzedSSID = cachedSSIDs[currentMenuSelection];
    analyzedRSSI = cachedRSSIs[currentMenuSelection];
    lastUpdateActionTime = millis();
    lastActivityTime = millis(); 
    currentState = STATE_DASHBOARD; 
    lastDebounceTime = millis();
  }
}

void handleDashboardInputs() {
  static unsigned long lastDashboardDebounce = 0;
  if (millis() - lastDashboardDebounce < 200) return;

  if (digitalRead(PIN_BTN_BACK) == LOW) {
    lastActivityTime = millis(); 
    
    // Kickoff a background update sweep silently without flashing the screen
    WiFi.scanNetworks(true); 
    currentState = STATE_MENU;
    lastDashboardDebounce = millis();
  }
}