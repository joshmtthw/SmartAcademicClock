#include "display.h"
#include "globals.h"

// 1. Color Helper
uint16_t C(uint8_t r, uint8_t g, uint8_t b) {
  return dma_display->color565(r, g, b);
}

// 2. Render logic extracted from your monolithic file
void renderMatrix() {
    dma_display->clearScreen();
    // ... Copy the body of renderMatrix() logic from the original file ...
    // Ensure you use 'g_temperature', 'g_humidity', 'g_termStart', etc. 
    // which are available through globals.h
    dma_display->flipDMABuffer();
}

void renderAnnouncementFrame() {
    dma_display->clearScreen();
    // ... Copy the body of renderAnnouncementFrame() logic from the original file ...
    // Using g_announceText, g_announceX, etc.
    dma_display->flipDMABuffer();
}