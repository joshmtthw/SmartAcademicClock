#ifndef AUDIO_H
#define AUDIO_H

#include <Arduino.h>

// Initializes the serial port for the DFPlayer
void initAudio();

// Sends raw 10-byte UART frames to the DFPlayer
void mp3Cmd(uint8_t cmd, uint16_t param);

// Helper to trigger specific actions
void playAlarm(uint8_t trackNumber, uint8_t volume);
void stopAudio();

#endif