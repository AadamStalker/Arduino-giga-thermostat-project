// globals.cpp
#include "globals.h"

// Objects
DHT dht(DHTPIN, DHTTYPE);
Arduino_H7_Video Display;
Arduino_GigaDisplayTouch TouchDetector;

// UI pointers
lv_obj_t *tempLabel, *setLabel, *menu_screen, *main_screen, *offTimeLabel, *onTimeLabel, *status_label;
lv_obj_t *garageTempLabel, *garage_screen, *garSetLabel, *garage_menu_screen, *garage_status_dot, *clock_label;
lv_obj_t *heating_label, *garage_heating_label, *garage_label, *basement_label;
lv_obj_t *garageOffTimeLabel, *garageOnTimeLabel;

// Variables
float temp_set_point = 21.5;
float gar_temp_set_point = 12;
float garageTemp = 20.0;
float temp_Night = 18;
float temp_Day = 21.5;
float temp = 22.0;
const float DEAD_BAND = 0.3;

bool flag;
bool isGarage = false;
bool isGarageMenu = false;
bool scheduledOverride = false;  

int off_time = 45;
int on_time = 30;
int gar_off_time = 45;
int gar_on_time = 30;
int dotCount = 0;

unsigned long lastHeatLabelUpdate = 0;
unsigned long lastGarageHeatLabelUpdate = 0;
unsigned long lastGarageUpdate = 0;
unsigned long lastDhtRead = 0;

// New millis() timer variables
unsigned long lastToggleTime = 0;
unsigned long currentInterval = 0;

const unsigned long GARAGE_TIMEOUT = 60000;
const unsigned long DHT_READ_INTERVAL = 5000;

// ... near your other timer variables
unsigned long lastWifiCheck = 0;
const unsigned long WIFI_CHECK_INTERVAL = 300000; // 5 minutes in ms

// WiFi
char ssid[] = "ssid";
char pass[] = "password";
WiFiServer server(80);
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP, "pool.ntp.org", 0 * 3600, 86400000);
