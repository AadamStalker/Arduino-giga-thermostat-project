// globals.h

// put lvgl_conf.h file in Library/LVGL/SRC

#pragma once

#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <NTPClient.h>
#include <lvgl.h>
#include <Arduino_H7_Video.h>
#include <Arduino_GigaDisplayTouch.h>
//#include <SimpleTimer.h>

// Pin and sensor configuration
#define RELAY1 2
#define DHTPIN 6
#define DHTTYPE DHT22

// Objects
extern DHT dht;
extern Arduino_H7_Video Display;
extern Arduino_GigaDisplayTouch TouchDetector;

// UI pointers
extern lv_obj_t *tempLabel, *setLabel, *menu_screen, *main_screen, *offTimeLabel, *onTimeLabel, *status_label;
extern lv_obj_t *garageTempLabel, *garage_screen, *garSetLabel, *garage_menu_screen, *garage_status_dot, *clock_label;
extern lv_obj_t *heating_label, *garage_heating_label, *garage_label, *basement_label;
extern lv_obj_t *garageOffTimeLabel, *garageOnTimeLabel;

// Variables
extern float temp_set_point, gar_temp_set_point, garageTemp, temp_Night, temp_Day, temp;
extern const float DEAD_BAND;

extern bool flag;
extern bool isGarage;
extern bool isGarageMenu;
extern bool scheduledOverride;  // Remember if we changed it

extern int off_time, on_time;
extern int gar_off_time, gar_on_time;
extern int dotCount;

extern unsigned long lastHeatLabelUpdate, lastGarageHeatLabelUpdate;
extern unsigned long lastGarageUpdate;
extern unsigned long lastDhtRead;
// New millis() timer variables for main thermostat
extern unsigned long lastToggleTime;
extern unsigned long currentInterval;

extern const unsigned long GARAGE_TIMEOUT;
extern const unsigned long DHT_READ_INTERVAL;

extern unsigned long lastWifiCheck;
extern const unsigned long WIFI_CHECK_INTERVAL;

// Timer
//extern SimpleTimer PWMTimer;

// WiFi
extern char ssid[];
extern char pass[];
extern WiFiServer server;
extern WiFiUDP ntpUDP;
extern NTPClient timeClient;
