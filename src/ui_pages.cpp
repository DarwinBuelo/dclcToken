#include "ui_pages.h"

// Include assets explicitly where parsed
#include "background.h"
#include "background1.h"
#include "loader.h"
#include "FreeSans7pt7b.h"
#include <Fonts/FreeSans9pt7b.h>     
#include <Fonts/FreeSansBold9pt7b.h> 

void runCleanBootLoader() {
  int step = 0;
  const char* bootNotes[5] = {
    "INITIALIZING CORE MATRIX NETWORK...", "MOUNTING HARDWARE PROTOCOLS...",
    "ALLOCATING MEMORY STACKS...", "ISOLATING TRIVERTER REGISTERS...",
    "SYSTEM DEPLOYMENT SUCCESSFUL."
  };

  while (step < BOOT_STEPS) {
    canvas.fillScreen(0x0000); 
    for (int row = 0; row < LOADER_H; row++) {
      for (int col = 0; col < LOADER_W; col++) {
        int flashIndex = row * LOADER_W + col;
        uint16_t pixelColor = pgm_read_word(&Gemini_Generated_Image_bf7iobbf7iobbf7i[flashIndex]);
        canvas.drawPixel(LOADER_X + col, LOADER_Y + row, pixelColor);
      }
    }
    float progressPercent = (float)(step + 1) / (float)BOOT_STEPS;
    int filledWidth = (int)(BAR_W * progressPercent);
    int displayPercentage = (int)(progressPercent * 100);

    canvas.drawRect(BAR_X, BAR_Y, BAR_W, BAR_H, 0x3A57); 
    canvas.fillRect(BAR_X, BAR_Y, filledWidth, BAR_H, 0x0AFB); 

    canvas.setFont(NULL); canvas.setTextSize(1); canvas.setTextColor(0x7BEF);
    int noteIndex = step / (BOOT_STEPS / 5);
    if (noteIndex > 4) noteIndex = 4;
    
    int16_t x1, y1; uint16_t w, h;
    canvas.getTextBounds(bootNotes[noteIndex], 0, 0, &x1, &y1, &w, &h);
    canvas.setCursor(160 - (w / 2), BAR_Y + 11); canvas.print(bootNotes[noteIndex]);

    String percentText = String(displayPercentage) + "%";
    canvas.getTextBounds(percentText.c_str(), 0, 0, &x1, &y1, &w, &h);
    canvas.setCursor(160 - (w / 2), BAR_Y - 11); canvas.setTextColor(0xFFFF);
    canvas.print(percentText.c_str());

    tft.drawRGBBitmap(0, 0, canvas.getBuffer(), screenWidth, screenHeight);
    step++; delay(40); 
  }
  delay(200); 
}

void renderSelectionMenuUI(GFXcanvas16 &cv) {
  cv.drawRGBBitmap(0, 0, (uint16_t*)image_data, 320, 240);
  drawCenteredString(cv, "NET ANALYST", 160, 22, 0xFFFF, &FreeSansBold9pt7b);

  cv.setFont(NULL); 
  cv.setTextSize(1);

  // --- RE-ROUTED COMPONENT CONDITION CHANNEL ---
  if (!initialScanComplete) {
    // Shows ONLY once on boot up
    drawCenteredString(cv, "SIGNAL RECON IN PROGRESS", 160, 95, 0x0AFB, NULL);
    drawCenteredString(cv, "SCANNING AREA AIRWAVES", 160, 115, 0xACD7, NULL);
    
    int animationTick = (millis() / 200) % 4;
    String trackingDots = "POLLING SPECTRUM DATA";
    for (int d = 0; d < animationTick; d++) trackingDots += ".";
    drawCenteredString(cv, trackingDots.c_str(), 160, 135, 0x52AA, NULL);
    drawCenteredString(cv, "HARDWARE SENSORS INITIALIZING - PLEASE WAIT", 160, 185, 0x52AA, NULL);
  } 
  else {
    // Stays perfectly static and responsive on your screen during all subsequent 1s background updates
    int visibleStart = 0;
    if (currentMenuSelection >= visibleStart + VISIBLE_ROWS) {
      visibleStart = currentMenuSelection - VISIBLE_ROWS + 1;
    } else if (currentMenuSelection < visibleStart) {
      visibleStart = currentMenuSelection;
    }

    int rowHeight = 18; int printedRowIdx = 0;

    for (int i = visibleStart; i < totalDiscoveredNetworks; i++) {
      if (printedRowIdx >= VISIBLE_ROWS) break; 
      int currentY = MENU_VIEW_Y + (printedRowIdx * rowHeight);
      
      if (i == currentMenuSelection) {
        cv.fillRect(MENU_VIEW_X, currentY, MENU_VIEW_W, 16, 0x0AFB);
        cv.setCursor(MENU_VIEW_X + 8, currentY + 4);
        cv.setTextColor(0x0000); 
        cv.printf("> %-26s [%d dBm]", cachedSSIDs[i].substring(0, 22).c_str(), cachedRSSIs[i]);
      } else {
        cv.setCursor(MENU_VIEW_X + 8, currentY + 4);
        cv.setTextColor(0xACD7); 
        cv.printf("  %-26s [%d dBm]", cachedSSIDs[i].substring(0, 22).c_str(), cachedRSSIs[i]);
      }
      printedRowIdx++;
    }

    drawLeftString(cv, "UP/DN: NAVIGATE", MENU_VIEW_X + 4, 185, 0x52AA, NULL);
    drawRightString(cv, "ENTER: LOCK TARGET", MENU_VIEW_X + MENU_VIEW_W - 4, 185, 0x0AFB, NULL);
  }
}

void refreshDashboardUI(GFXcanvas16 &cv, String ssid, int16_t rssi) {
  cv.drawRGBBitmap(0, 0, (uint16_t*)ui_background_bitmap, screenWidth, screenHeight);
  uint16_t statusColor = 0x7BEF; String statusLabel = "WEAK"; int activeSegments = 0; 

  if (rssi >= -50)       { statusLabel = "EXCELLENT"; statusColor = 0x05FF; activeSegments = 5; } 
  else if (rssi >= -65)  { statusLabel = "STRONG";    statusColor = 0x0660; activeSegments = 4; } 
  else if (rssi >= -78)  { statusLabel = "FAIR";      statusColor = 0xEFE0; activeSegments = 3; } 
  else if (rssi >= -90)  { statusLabel = "POOR";      statusColor = 0xDC60; activeSegments = 2; }
  else if (rssi >= -100) { statusLabel = "WEAK";      statusColor = 0x7BEF; activeSegments = 1; }
  else                   { statusLabel = "NO SIGNAL"; statusColor = 0xF800; activeSegments = 0; } 

  applyArcMaskShader(cv, ARC_CENTER_X, ARC_CENTER_Y, ARC_R_IN, ARC_R_OUT, activeSegments, ARC_MASK_COLOR);
  drawLeftString(cv, "IM 102", TOP_LEFT_X, TOP_CORNER_Y, 0x7BEF, NULL);
  drawRightString(cv, "S.Y 2026", TOP_RIGHT_X, TOP_CORNER_Y, 0x7BEF, NULL);

  idScrollCanvas.fillScreen(0); int textWidth = ssid.length() * 6;
  idScrollCanvas.setFont(NULL); idScrollCanvas.setTextSize(1);

  if (textWidth <= SSID_MAX_WIDTH) {
    idScrollCanvas.setCursor((SSID_MAX_WIDTH - textWidth) / 2, 3);
    idScrollCanvas.setTextColor(1); idScrollCanvas.print(ssid.c_str());
  } else {
    idScrollCanvas.setCursor(scrollX, 3);
    idScrollCanvas.setTextColor(1); idScrollCanvas.print(ssid.c_str());
  }
  cv.drawBitmap(SSID_BOX_X, SSID_BOX_Y, idScrollCanvas.getBuffer(), SSID_MAX_WIDTH, 14, 0xFFFF);

  drawCenteredString(cv, "Script Kiddie", BRAND_CENTER_X, BRAND_LABEL_Y, 0x7BEF, NULL); 
  drawCenteredString(cv, "ESP-S3 DEV", BRAND_CENTER_X, BRAND_VALUE_Y, 0xFFFF, NULL); 
  drawCenteredString(cv, "RSSI", RSSI_CENTER_X, RSSI_LABEL_Y, 0x7BEF, NULL);
  
  String rssiStr = String(rssi) + " dBm";
  drawCenteredString(cv, rssiStr.c_str(), RSSI_CENTER_X, RSSI_VALUE_Y, 0xFFFF, &FreeSans7pt7b);
  drawCenteredString(cv, "STATUS", STAT_CENTER_X, STAT_LABEL_Y, 0x7BEF, NULL);
  drawCenteredString(cv, statusLabel.c_str(), STAT_CENTER_X, STAT_VALUE_Y, statusColor, &FreeSans7pt7b);
}