#ifndef WIFI_TOOLS_H
#define WIFI_TOOLS_H

#include <Arduino.h>
#include <WiFi.h>

// ===================== WIFI SCAN STORAGE ====================
extern int scanCount;
extern String scanSSIDs[64];
extern String scanBSSIDs[64];
extern int scanChannels[64];

// ===================== FUNCTION DECLARATIONS ================
bool initWiFiMinimal();
void setAPForAttack(int channel, uint8_t* spoof_mac, const char *apname = "ghost32");

#endif // WIFI_TOOLS_H
