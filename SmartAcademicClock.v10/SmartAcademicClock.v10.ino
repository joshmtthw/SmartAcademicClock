/*
 * SMART ACADEMIC CLOCK — ESP32 NodeMCU-32S
 * Soft-AP web dashboard + local modular architecture
 */

#include <WiFi.h>
#include <time.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <RTClib.h>
#include <ESP32-HUB75-MatrixPanel-I2S-DMA.h>
#include <DHT.h>

// ─────────────────────────────────────────────
//  MODULAR SYSTEM HEADER INTERFACES
// ─────────────────────────────────────────────
#include "globals.h"
#include "web_pages.h"
#include "web_server.h"
#include "display.h"
#include "fan.h"
#include "rtc.h"
#include "semester.h"
#include "audio.h"

// ─────────────────────────────────────────────
//  WIFI NETWORK CREDENTIALS
// ─────────────────────────────────────────────
const char* AP_SSID      = "EECE_Faculty_Clock";
const char* AP_PASSWORD  = "schoolofeece";

const char* STA_SSID     = "PLDTHOMEFIBR60505";
const char* STA_PASSWORD = "Jeremiah29:11";

// ─────────────────────────────────────────────
//  NVS SPACE DEFINITIONS (Matches globals.h)
// ─────────────────────────────────────────────
const char* NVS_NS      = "academic";
const char* NVS_TERMKEY = "termStart";
const char* NVS_WEEKKEY = "termWeeks";

// ─────────────────────────────────────────────
//  HARDWARE OBJECT ALLOCATIONS (Matches globals.h)
// ─────────────────────────────────────────────
Preferences preferences;
RTC_DS3231  rtc;
MatrixPanel_I2S_DMA *dma_display = nullptr;
DHT dht(DHT_PIN, DHT_TYPE);

// ─────────────────────────────────────────────
//  GLOBAL STATE VARIABLES (Matches globals.h)
// ─────────────────────────────────────────────
float    g_temperature  = 0.0f;
float    g_humidity     = 0.0f;
uint32_t g_termStart    = 0;
int      g_termWeeks    = 11;

bool     g_rtcAvail     = false;
bool     g_timeSynced   = false;
uint32_t g_fallbackBase = 1735689600UL;

bool     g_fanOn        = false;
bool     g_fanManual    = false;
bool     g_fanForced    = false;

String        g_announceText  = "";
unsigned long g_announceUntil = 0;
int           g_announceX     = 64;

// ─────────────────────────────────────────────
//  THE COMPILER ENTRY POINT: SETUP
// ─────────────────────────────────────────────
void setup() {
  Serial.begin(115200);

  // 1. Initialize System Storage Configuration
  g_termStart = nvsLoadTermStart();
  g_termWeeks = nvsLoadTermWeeks();

  // 2. Initialize Core Submodule Hardware
  initFan();
  initRTC();
  initAudio();

  // 3. Setup and Allocate I2S DMA LED Matrix Graphics Driver
  HUB75_I2S_CFG mxConfig(PANEL_RES_X, PANEL_RES_Y, PANEL_CHAIN);
  dma_display = new MatrixPanel_I2S_DMA(mxConfig);
  dma_display->begin();
  dma_display->setBrightness8(90); // Comfort layout scaling
  dma_display->clearScreen();

  // 4. Initialize Sensor Hub
  dht.begin();

  // 5. Establish local AP Interface Network Boundaries
  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASSWORD);
  Serial.println("[WIFI] local soft-AP online at 192.168.4.1");

  // 6. Bind Server Routes and Launch the Interface Engine
  setupServerRoutes();
}

// ─────────────────────────────────────────────
//  THE RUNTIME RUN FRAMEWORK: LOOP
// ─────────────────────────────────────────────
static unsigned long lastSensor = 0;
static unsigned long lastMatrix = 0;

void loop() {
  // Always let the webserver handle network tasks first
  server.handleClient(); 

  unsigned long now = millis();

  // Periodic Environmental Telemetry Monitoring Loop (~2.2 seconds)
  if (now - lastSensor >= 2200) {
    lastSensor = now;
    float t = dht.readTemperature();
    float h = dht.readHumidity();
    if (!isnan(t)) g_temperature = t;
    if (!isnan(h)) g_humidity    = h;
    
    // Call the fan module to automatically check adjustments
    updateFan();
  }

  // Handle active rendering multiplex boundaries
  bool announceActive = (g_announceUntil != 0 && now < g_announceUntil);

  if (announceActive) {
    // Renders the moving marquee window safely
    renderAnnouncementFrame();
  } else {
    // Standard Time/Date dashboard multiplex refresh clock line (1 Second)
    if (now - lastMatrix >= 1000) {
      lastMatrix = now;
      renderMatrix();
    }
  }
}