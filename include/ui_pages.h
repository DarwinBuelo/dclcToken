#ifndef UI_PAGES_H
#define UI_PAGES_H

#include "config.h"
#include "display_utils.h"

void runCleanBootLoader();
void renderSelectionMenuUI(GFXcanvas16 &cv);
void refreshDashboardUI(GFXcanvas16 &cv, String ssid, int16_t rssi);

#endif