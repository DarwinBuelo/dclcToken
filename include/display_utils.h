#ifndef DISPLAY_UTILS_H
#define DISPLAY_UTILS_H

#include "config.h"

void drawLeftString(GFXcanvas16 &cv, const char* text, int x, int y, uint16_t color, const GFXfont *font);
void drawRightString(GFXcanvas16 &cv, const char* text, int x, int y, uint16_t color, const GFXfont *font);
void drawCenteredString(GFXcanvas16 &cv, const char* text, int centerX, int y, uint16_t color, const GFXfont *font);
void applyArcMaskShader(GFXcanvas16 &cv, int cx, int cy, int rIn, int rOut, int activeSegments, uint16_t color);
void calculateMarqueeMovement(String ssid);

#endif