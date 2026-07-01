#include "web_server.h"
#include "web_pages.h" // To access PAGE_HTML, PAGE_CSS, etc.
#include "globals.h"   // To access the global variables (g_temperature, etc.)

void setupServerRoutes() {
  // Move all your server.on and handlePost routes from the original setup() to here
  server.on("/", HTTP_GET, []() {
    server.send_P(200, "text/html", PAGE_HTML);
  });
  
// ─────────────────────────────────────────────
//  JSON HELPERS  (no ArduinoJson required)
// ─────────────────────────────────────────────
// Extract a signed 64-bit integer from a JSON body (bare number value).
long long jsonLong(const String& body, const char* key) {
  String k = String("\"") + key + "\":";
  int i = body.indexOf(k);
  if (i < 0) return -1;
  return atoll(body.substring(i + k.length()).c_str());
}

// Extract a string value (content between the first pair of quotes after key).
String jsonStr(const String& body, const char* key) {
  String k = String("\"") + key + "\":\"";
  int i = body.indexOf(k);
  if (i < 0) return "";
  int s = i + k.length();
  int e = body.indexOf("\"", s);
  return body.substring(s, e);
}
  
  server.begin();
}