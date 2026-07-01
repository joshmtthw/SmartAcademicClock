#include "audio.h"
#include "globals.h" // Ensures access to Serial2

void initAudio() {
  // Use Serial2 (common for ESP32/DFPlayer)
  Serial2.begin(9600, SERIAL_8N1, 35, 33); 
}

void mp3Cmd(uint8_t cmd, uint16_t param) {
  uint8_t f[10] = {0x7E, 0xFF, 0x06, cmd, 0x00,
                   (uint8_t)(param >> 8), (uint8_t)(param), 0, 0, 0xEF};
  uint16_t cs = 0;
  for(int i = 1; i <= 6; i++) cs -= f[i];
  f[7] = cs >> 8; 
  f[8] = cs & 0xFF;
  
  Serial2.write(f, 10);
}

void playAlarm(uint8_t trackNumber, uint8_t volume) {
  mp3Cmd(0x06, volume); // Set volume
  delay(20);            // Small delay for the DFPlayer's internal buffer
  mp3Cmd(0x03, trackNumber); // Play specific file
}

void stopAudio() {
  mp3Cmd(0x16, 0); // Command 0x16 stops playback
}