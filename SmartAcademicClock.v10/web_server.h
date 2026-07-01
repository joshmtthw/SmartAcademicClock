#ifndef WEB_SERVER_H
#define WEB_SERVER_H

#include <Arduino.h>
#include <WebServer.h> // Keep this for the 'server' object type

// Forward declaration of the global server object so other files can see it
extern WebServer server;

// Function declarations (Prototypes)
void setupServerRoutes(); // You will define the actual routes here
String buildStatusJson(); // Used by the status endpoint

#endif