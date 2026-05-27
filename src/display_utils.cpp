#include "display_utils.h"

void drawLeftString(GFXcanvas16 &cv, const char* text, int x, int y, uint16_t color, const GFXfont *font) {
  cv.setFont(font);
  if (font == NULL) cv.setTextSize(1);
  int exactY = (font == NULL) ? (y - 6) : y;
  cv.setCursor(x, exactY);
  cv.setTextColor(color);
  cv.print(text);
}

void drawRightString(GFXcanvas16 &cv, const char* text, int x, int y, uint16_t color, const GFXfont *font) {
  int16_t x1, y1; uint16_t w, h;
  cv.setFont(font);
  if (font == NULL) cv.setTextSize(1);
  cv.getTextBounds(text, 0, 0, &x1, &y1, &w, &h); 
  int exactX = x - w;
  int exactY = (font == NULL) ? (y - 6) : y;
  cv.setCursor(exactX, exactY);
  cv.setTextColor(color);
  cv.print(text);
}

void drawCenteredString(GFXcanvas16 &cv, const char* text, int centerX, int y, uint16_t color, const GFXfont *font) {
  int16_t x1, y1; uint16_t w, h;
  cv.setFont(font);
  if (font == NULL) cv.setTextSize(1); 
  cv.getTextBounds(text, 0, 0, &x1, &y1, &w, &h);
  int exactX = centerX - (w / 2);
  int exactY = (font == NULL) ? (y - 6) : y;
  cv.setCursor(exactX, exactY);
  cv.setTextColor(color);
  cv.print(text);
}

void applyArcMaskShader(GFXcanvas16 &cv, int cx, int cy, int rIn, int rOut, int activeSegments, uint16_t color) {
  if (activeSegments >= 5) return; 
  int rInSq = rIn * rIn;
  int rOutSq = rOut * rOut;
  float bounds[6] = { 3.2289, 2.5133, 1.8849, 1.2566, 0.6283, -0.0873 };
  float cutoffAngle = bounds[activeSegments];

  int xMin = cx - rOut;
  int xMax = cx + rOut;
  int yMin = cy - rOut;
  int yMax = cy + 12; 

  for (int y = yMin; y <= yMax; y++) {
    for (int x = xMin; x <= xMax; x++) {
      int dx = x - cx;
      int dy = cy - y; 
      int distSq = dx * dx + dy * dy;

      if (distSq >= rInSq && distSq <= rOutSq) {
        float angle = atan2((float)dy, (float)dx);
        if (angle < -1.5708) angle += 6.2832;
        if (angle < cutoffAngle) {
          cv.drawPixel(x, y, color);
        }
      }
    }
  }
}

void calculateMarqueeMovement(String ssid) {
  int textWidth = ssid.length() * 6;
  if (textWidth <= SSID_MAX_WIDTH) {
    scrollX = 0; scrollPauseCounter = 0; return;
  }
  if (scrollX == 0 && scrollPauseCounter < 45) { 
    scrollPauseCounter++; return;
  }
  int maxScrollLeft = SSID_MAX_WIDTH - textWidth - 10; 
  if (scrollX > maxScrollLeft) {
    scrollX -= 1; 
  } else {
    scrollPauseCounter++;
    if (scrollPauseCounter > 105) { 
      scrollX = 0; scrollPauseCounter = 0;  
    }
  }
}