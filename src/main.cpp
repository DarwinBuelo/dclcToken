#include "config.h"
#include "inputs.h"
#include "ui_pages.h"
#include "display_utils.h"
#include <SPI.h>
#include <WiFi.h>
#include "esp_sleep.h" 

// --- Global Variable Instantiations ---
Adafruit_ST7789 tft = Adafruit_ST7789(TFT_CS, TFT_DC, TFT_RST);
const int screenWidth = 320;
const int screenHeight = 240;
GFXcanvas16 canvas(screenWidth, screenHeight);
GFXcanvas1 idScrollCanvas(SSID_MAX_WIDTH, 14);

AppState currentState = STATE_BOOT;
String cachedSSIDs[MAX_NETWORKS];
int16_t cachedRSSIs[MAX_NETWORKS];
int totalDiscoveredNetworks = 0;
int currentMenuSelection = 0;

String analyzedSSID = "";
int16_t analyzedRSSI = -105;
int scrollX = 0;           
int scrollPauseCounter = 0;
unsigned long lastFrameTime = 0;
unsigned long lastUpdateActionTime = 0;
const unsigned long refreshInterval = 3000;
const int frameDelay = 35; 

unsigned long lastActivityTime = 0; 
unsigned long lastMenuScanTime = 0; 

// Synchronization Flag for the UI Overlay
bool initialScanComplete = false; 

void setup() {
  Serial.begin(115200);
  delay(500);

  pinMode(TFT_BLK, OUTPUT);
  digitalWrite(TFT_BLK, HIGH); 

  pinMode(PIN_BTN_UP, INPUT_PULLUP);
  pinMode(PIN_BTN_DOWN, INPUT_PULLUP);
  pinMode(PIN_BTN_ENTER, INPUT_PULLUP);
  pinMode(PIN_BTN_BACK, INPUT_PULLUP);

  SPI.begin(TFT_SCLK, -1, TFT_MOSI, TFT_CS);
  tft.init(240, 320); 
  tft.setSPISpeed(40000000); 
  tft.invertDisplay(false); 
  tft.setRotation(1); 

  idScrollCanvas.setTextWrap(false);

  runCleanBootLoader();

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  // Kickoff the initial boot scan
  WiFi.scanNetworks(true); 
  initialScanComplete = false; // Ensures the overlay displays only on boot
  totalDiscoveredNetworks = 0;
  currentState = STATE_MENU;

  lastActivityTime = millis(); 
  lastMenuScanTime = millis();
}

void loop() {
  unsigned long currentMillis = millis();

  // Inactivity Sleep Monitor
  if (currentMillis - lastActivityTime >= SLEEP_TIMEOUT_MS) {
    enterLightSleep();
    currentMillis = millis(); 
  }

  switch (currentState) {
    case STATE_MENU: { 
      // Inputs remain completely responsive as long as the initial boot screen is gone
      if (initialScanComplete) {
        handleMenuInputs(); 
      }

      int16_t scanStatus = WiFi.scanComplete();
      
      if (scanStatus >= 0) { 
        totalDiscoveredNetworks = (scanStatus > MAX_NETWORKS) ? MAX_NETWORKS : scanStatus;
        if (totalDiscoveredNetworks > 0) {
          for (int i = 0; i < totalDiscoveredNetworks; i++) {
            cachedSSIDs[i] = WiFi.SSID(i);
            cachedRSSIs[i] = WiFi.RSSI(i);
          }
        } else {
          cachedSSIDs[0] = "No Networks Located";
          cachedRSSIs[0] = -105;
          totalDiscoveredNetworks = 1;
        }
        WiFi.scanDelete();
        
        // Mark the initial boot sequence finished
        initialScanComplete = true; 
        
        if (currentMenuSelection >= totalDiscoveredNetworks) {
          currentMenuSelection = totalDiscoveredNetworks - 1;
        }
        if (currentMenuSelection < 0) currentMenuSelection = 0;
        
        lastMenuScanTime = millis(); 
      } 
      else if (scanStatus == WIFI_SCAN_FAILED) {
        WiFi.scanDelete();
        initialScanComplete = true;
        lastMenuScanTime = millis();
      }

      // Silent background ticker refresh loop
      if (scanStatus != WIFI_SCAN_RUNNING && (currentMillis - lastMenuScanTime >= 1000)) {
        WiFi.scanNetworks(true); 
      }

      if (currentMillis - lastFrameTime >= frameDelay) {
        lastFrameTime = currentMillis;
        renderSelectionMenuUI(canvas);
        tft.drawRGBBitmap(0, 0, canvas.getBuffer(), screenWidth, screenHeight);
      }
      break;
    } 

    case STATE_DASHBOARD:
      handleDashboardInputs(); 
      if (currentMillis - lastFrameTime >= frameDelay) {
        lastFrameTime = currentMillis;
        calculateMarqueeMovement(analyzedSSID);
        refreshDashboardUI(canvas, analyzedSSID, analyzedRSSI);
        tft.drawRGBBitmap(0, 0, canvas.getBuffer(), screenWidth, screenHeight);
      }

      if (currentMillis - lastUpdateActionTime >= refreshInterval) {
        lastUpdateActionTime = currentMillis;
        int liveScan = WiFi.scanNetworks();
        for (int i = 0; i < liveScan; i++) {
          if (WiFi.SSID(i) == analyzedSSID) {
            analyzedRSSI = WiFi.RSSI(i);
            break;
          }
        }
        WiFi.scanDelete();
      }
      break;
  }
}

void enterLightSleep() {
  WiFi.mode(WIFI_OFF);
  delay(60); 

  digitalWrite(TFT_BLK, LOW);
  delay(30); 

  gpio_wakeup_enable((gpio_num_t)PIN_BTN_UP,    GPIO_INTR_LOW_LEVEL);
  gpio_wakeup_enable((gpio_num_t)PIN_BTN_DOWN,  GPIO_INTR_LOW_LEVEL);
  gpio_wakeup_enable((gpio_num_t)PIN_BTN_ENTER, GPIO_INTR_LOW_LEVEL);
  gpio_wakeup_enable((gpio_num_t)PIN_BTN_BACK,  GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();

  esp_light_sleep_start();

  digitalWrite(TFT_BLK, HIGH);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  // Background refresh seamlessly on wake up (no full-screen cover)
  WiFi.scanNetworks(true);

  lastActivityTime = millis();
  lastMenuScanTime = millis(); 
  delay(250); 
}