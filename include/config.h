#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// --- System State Architecture ---
enum AppState { STATE_BOOT, STATE_MENU, STATE_DASHBOARD };

// --- 4-Button Hardware Navigation Interface Pins ---
#define PIN_BTN_UP       35    
#define PIN_BTN_DOWN     36    
#define PIN_BTN_ENTER    37    
#define PIN_BTN_BACK     38    

// --- Network Cache Matrix Settings ---
#define MAX_NETWORKS     40

// --- Menu Viewport Alignment Layout Grid ---
#define MENU_VIEW_X      20    
#define MENU_VIEW_Y      56    
#define MENU_VIEW_W      280   
#define VISIBLE_ROWS     6     

// --- Full-Screen Loader Grid Layout ---
#define BOOT_STEPS       50    
#define LOADER_W         320   
#define LOADER_H         238   
#define LOADER_X         0     
#define LOADER_Y         1     
#define BAR_X            60    
#define BAR_Y            210   
#define BAR_W            200   
#define BAR_H            5     

// --- Gauge Calibration Arc Mask Parameters ---
#define ARC_CENTER_X    160    
#define ARC_CENTER_Y    148    
#define ARC_R_IN        70     
#define ARC_R_OUT       100    
#define ARC_MASK_COLOR  0x0823 

// --- Branded Dashboard Position Layout Grid ---
#define TOP_LEFT_X      14    
#define TOP_RIGHT_X     306   
#define TOP_CORNER_Y    12    
#define SSID_CENTER_X   160   
#define SSID_VALUE_Y    128   
#define SSID_MAX_WIDTH  140   
#define SSID_BOX_X      90    
#define SSID_BOX_Y      116   
#define BRAND_CENTER_X  160   
#define BRAND_LABEL_Y   145   
#define BRAND_VALUE_Y   173   
#define RSSI_CENTER_X   60    
#define RSSI_LABEL_Y    187   
#define RSSI_VALUE_Y    205   
#define STAT_CENTER_X   260   
#define STAT_LABEL_Y    187   
#define STAT_VALUE_Y    205   

// --- Display Hardware Settings ---
#define TFT_SCLK      7   
#define TFT_MOSI      6   
#define TFT_RST       5   
#define TFT_DC        4   
#define TFT_CS        8   
#define TFT_BLK       9   

// --- Power Management Configuration ---
#define SLEEP_TIMEOUT_MS  30000  // Time in milliseconds before sleep (30 seconds)

extern unsigned long lastActivityTime;
void enterLightSleep();

// --- Shared Core References (Exposed Globally) ---
extern bool initialScanComplete;
extern unsigned long lastMenuScanTime;
extern Adafruit_ST7789 tft;
extern GFXcanvas16 canvas;
extern GFXcanvas1 idScrollCanvas;
extern const int screenWidth;
extern const int screenHeight;

extern AppState currentState;
extern String cachedSSIDs[MAX_NETWORKS];
extern int16_t cachedRSSIs[MAX_NETWORKS];
extern int totalDiscoveredNetworks;
extern int currentMenuSelection;

extern String analyzedSSID;
extern int16_t analyzedRSSI;
extern int scrollX;           
extern int scrollPauseCounter;
extern unsigned long lastUpdateActionTime;
extern const unsigned long refreshInterval;

#endif