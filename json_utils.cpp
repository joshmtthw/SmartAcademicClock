#include "json_utils.h"

long long jsonLong(const String& body, const char* key) {
  String k = String("\"") + key + "\":";
  int i = body.indexOf(k);
  if (i < 0) return -1;
  return atoll(body.substring(i + k.length()).c_str());
}

String jsonStr(const String& body, const char* key) {
  String k = String("\"") + key + "\":\"";
  int i = body.indexOf(k);
  if (i < 0) return "";
  int s = i + k.length();
  int e = body.indexOf("\"", s);
  return body.substring(s, e);
}
