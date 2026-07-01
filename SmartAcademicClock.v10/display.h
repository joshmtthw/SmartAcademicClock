#ifndef DISPLAY_H
#define DISPLAY_H

#include <Arduino.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>

// Function prototypes
void renderMatrix();
void renderAnnouncementFrame();
uint16_t C(uint8_t r, uint8_t g, uint8_t b); // Color helper

#endif