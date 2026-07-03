#pragma once
/*
 * matrix_render.h — HUB75 LED matrix drawing: clock/week idle screen and
 * the scrolling announcement marquee.
 */
#include <Arduino.h>

uint16_t C(uint8_t r, uint8_t g, uint8_t b);
void renderMatrixFrame();
