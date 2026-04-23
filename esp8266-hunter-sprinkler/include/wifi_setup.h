#ifndef WIFI_SETUP_H
#define WIFI_SETUP_H

#include <WiFi.h>
#include <ESPAsyncWiFiManager.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>

#include <global_config.h>
#include <mqtt.h>

MQTT setup_wifi();
bool checkWifiConnection(bool nextTimeShouldReboot);

#endif
