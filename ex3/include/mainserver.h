#ifndef ___MAIN_SERVER__
#define ___MAIN_SERVER__
#include <Arduino.h>
#include <WiFi.h>
#include <WebServer.h>
#include "global.h"

#define LED1_PIN 48   // D13 (LED tích hợp + chân header 13)
#define LED2_PIN 47   // D12 (chân header 12 trên YoloUNO)
#ifndef BOOT_PIN
#define BOOT_PIN 0
#endif
//extern WebServer server;

//extern bool isAPMode;




String mainPage();
String settingsPage();

void startAP();
void setupServer();
void connectToWiFi();

void main_server_task(void *pvParameters);

#endif