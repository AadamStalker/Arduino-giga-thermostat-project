//main.ino

/*

Program for the hub controller of the house thermostat system.

main: contains the main logic for turning on and off the boiler, the wifi connection over port 80, aswell as handles the time functions
such as creating the schedule.

buttons: The buttons file contains the callback buttons when switching screens or increasing/decreasing values such as temp or idle period.

globals: Globals is the file which contains all global var declerations.

ui: The ui file contains the beef of the sceen interface where elements are positioned and placed on the display.


To change the schdedule: This file contains hardcoded values in the loop function, it is currently set to 18C at 11pm and returns to the normal
schedule at 5am. 

To change default values for temp or on/off time: These values are declared in the globals.cpp, change them as you wish.

Summary: This program is used to display tempuratures for the basement thermostat, set and adjust a setpoint to a specific prefered temperature, adjust the soak period
between cycles, and communicate with the garage thermostat to do the same functions as above.

*/

#include <Arduino.h>
#include <DHT.h>
#include <Arduino_GigaDisplay_GFX.h>
#include <Arduino_H7_Video.h>
//#include <SimpleTimer.h>
#include "Arduino_GigaDisplayTouch.h"
#include <NTPClient.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <time.h>
#include "globals.h"
#include "ui.h"
#include "buttons.h"

WiFiUDP Udp;
unsigned int localUdpPort = 4210;  // Port to listen on
char packetBuffer[255];            // Buffer for incoming packets



// Arduino setup function
void setup() {
  Serial.begin(115200);

  dht.begin();             // Start temperature sensor
  Display.begin();         // Start display
  TouchDetector.begin();   // Start touch screen

  lv_obj_clean(lv_scr_act());  // Clear screen before drawing UI
  build_main_screen();     // Load main UI
  create_garage_screen(); 
  create_menu_screen();

  lv_timer_handler();  // Force one immediate UI update
  delay(10);           // Tiny delay to let it process

  pinMode(RELAY1, OUTPUT);
  digitalWrite(RELAY1, LOW); // Relay initially OFF (assuming active LOW)
  flag = false;                // Reset relay state flag

    WiFi.begin(ssid, pass);
  while (WiFi.status() != WL_CONNECTED) {
    lv_timer_handler();  // Allow LVGL to update during WiFi blocking
    delay(1000);
    Serial.println("Connecting...");
  }

  Serial.println("Connected! IP address: ");
  Serial.println(WiFi.localIP());
  Udp.begin(localUdpPort);
  timeClient.begin();
// Define the time zone for Mountain Time (UTC-7) with DST rules
// MST7MDT: Standard is -7, Daylight is -6
// M3.2.0: DST starts on the 2nd Sunday of March
// M11.1.0: DST ends on the 1st Sunday of November
setenv("TZ", "MST7MDT,M3.2.0,M11.1.0", 1); // Then, set the time zone rule
tzset();
}


// Arduino loop function
void loop() {
  unsigned long currentMillis = millis();
  // 1. GET THE TIME (MUST BE FIRST)
  // Declare variables in the loop's main scope
  int currentHour = 0;
  int currentMinute = 0;
  struct tm timeinfo;
  char timeString[10];
  
  // Get the current time in UTC from the NTP client
  time_t epochTime = timeClient.getEpochTime();
  // Convert UTC to local time (using your "TZ" setting)
  localtime_r(&epochTime, &timeinfo);
  
  // Check if the time has been synced
  if (epochTime > 1000) { 
    strftime(timeString, sizeof(timeString), "%H:%M", &timeinfo);
    lv_label_set_text(clock_label, timeString);
    currentHour = timeinfo.tm_hour;
    currentMinute = timeinfo.tm_min;
  } else {
    lv_label_set_text(clock_label, "--:--");
  }

  //  CHECK FOR CRITICAL WINDOW 
  bool isCriticalTime = (currentHour == 4 && currentMinute == 59) ||
                        (currentHour == 5 && currentMinute == 0) ||
                        (currentHour == 22 && currentMinute == 59) ||
                        (currentHour == 23 && currentMinute == 0);

  if (!isCriticalTime) {
    timeClient.update(); // This is safe to call now.
  }

  lv_timer_handler();  // Let LVGL handle UI events
  
// === NEW NON-BLOCKING UDP & TIMEOUT LOGIC ===

  // 1. Check if a UDP packet has arrived
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    
    // Read the packet
    int len = Udp.read(packetBuffer, 255);
    if (len > 0) {
      packetBuffer[len] = 0; // Null-terminate the string
    }

    // Parse the garage temperature
    garageTemp = String(packetBuffer).toFloat();
    if(isnan(garageTemp)){
      garageTemp = NAN;
    }

    // --- Instantly send a reply ---
    String message = String(gar_temp_set_point) + "," + String(gar_off_time) + "," + String(gar_on_time); 
    
    // Send reply back to the IP and port it came from
    Udp.beginPacket(Udp.remoteIP(), Udp.remotePort());
    Udp.print(message);
    Udp.endPacket();

    // --- Mark garage as ONLINE ---
    lastGarageUpdate = currentMillis; // Reset the timeout timer
    lv_label_set_text(status_label, "Status:");
    lv_obj_set_style_bg_color(garage_status_dot, lv_color_hex(0x00FF00), LV_PART_MAIN); // green
  }

  // 2. Check for a timeout in *every* loop

  
  // If 60 seconds (60000 ms) have passed since the last message
  if (currentMillis - lastGarageUpdate > GARAGE_TIMEOUT) 
  {
    
    // --- Mark garage as OFFLINE ---
    lv_label_set_text(status_label, "Status: Offline");
    lv_obj_set_style_bg_color(garage_status_dot, lv_color_hex(0xFF0000), LV_PART_MAIN); // red
    garageTemp = NAN; // Set temp to Not-a-Number
  }

   // === END OF NEW LOGIC ===

   isGarage = lv_disp_get_scr_act(NULL) == garage_screen; // a check if the current screen is the garage screen
  

// Read DHT sensor only every 5 seconds
  if (currentMillis - lastDhtRead > DHT_READ_INTERVAL) {
    lastDhtRead = currentMillis;
    float newTemp = dht.readTemperature(); // Read into a temporary variable

    // Check if the read failed (returns NAN on failure)
    if (isnan(newTemp)) {
      Serial.println("DHT Read FAILED! Forcing safe temp.");
      temp = 99.0; // Set to a high, safe temperature to force heat OFF
    } else {
      temp = newTemp; // Read was good, update the global temp
    }
  }

//ajust the values below based on prefered schedule (military time)
  
  // Check if the current time is within the "night" period (e.g., 11 PM to 5 AM)
  bool isNightTime = (currentHour >= 23 || currentHour < 5);

  if (isNightTime && !scheduledOverride) {
    // It's night, and the schedule is not set yet. 
    //Switch to NIGHT temp.
    temp_set_point = temp_Night;
    scheduledOverride = true;
    Serial.println("Switched to NIGHT schedule.");

  } 
  else if (!isNightTime && scheduledOverride) {
    // It's day, and the schedule is still set to night. 
    //Switch to DAY temp.
    temp_set_point = temp_Day;
    scheduledOverride = false;
    Serial.println("Switched to DAY schedule.");
  }

  float temp_set_point_ref = temp_set_point;
  int off_time_ref = off_time;
  int on_time_ref = on_time;

  // convert off time in mins to ms
  int off_time_ms = off_time_ref * 60000;
  int on_time_ms  = on_time_ref  * 60000;

// Relay logic

// If temperature is below the turn-on threshold and relay is off
if ((temp < (temp_set_point_ref - DEAD_BAND)) && (!flag))
  {
    digitalWrite(RELAY1, HIGH); // Turn relay ON
    flag = true;
    currentInterval = on_time_ms; // Set run time ON
    lastToggleTime = currentMillis;          // Cature the ON Start
    Serial.println("Heat On Timer Run");
  }
  else 
  {
    // If temperature is above the turn-off threshold and relay is on
    if ((temp > (temp_set_point_ref + DEAD_BAND)) && flag)
    {
      digitalWrite(RELAY1, LOW); // Turn relay OFF
      flag = false;
      Serial.println("Heat Off");
    }

    // If relay is running (flag=true), check if the timer is ready
    if (flag && (currentMillis - lastToggleTime >= currentInterval)) 
    {
      digitalWrite(RELAY1, !digitalRead(RELAY1)); // Toggle relay
      lastToggleTime = currentMillis; // Reset timer
      
      // Update next interval based on new relay state
      if (digitalRead(RELAY1) == HIGH) 
      {
        currentInterval = on_time_ms;
      } 
      else 
      {
        currentInterval = off_time_ms;
      }
      Serial.println("Heat Toggle");
    }
  }

  //buffers for printing labels
  char temp_buf[32], set_buf[32];
  char gar_temp_buf[32], gar_set_buf[32];



  if (!isGarage) {

    // Update screen labels
    snprintf(temp_buf, sizeof(temp_buf), "%.1f °C", temp);
    snprintf(set_buf, sizeof(set_buf), "%.1f °C", temp_set_point_ref);

//update heating label
if (flag) {
  if (currentMillis - lastHeatLabelUpdate > 500) { // Only run this code every 500ms
    lastHeatLabelUpdate = currentMillis;
    dotCount = (dotCount + 1) % 4; // Increment and wrap 0, 1, 2, 3
    String dots = "";
    for (int i = 0; i < dotCount; i++) {
      dots += ".";
    }
    lv_label_set_text(heating_label, ("Heating" + dots).c_str());
  }
} else {
  lv_label_set_text(heating_label, "");
  dotCount = 0; // Reset dots when off
}
  }



  //if the current screen is the garage screen, proceed updating it with garage specific values
  if (isGarage) {

    // Update screen labels
    snprintf(gar_temp_buf, sizeof(gar_temp_buf), "%.1f °C", garageTemp);
    snprintf(gar_set_buf, sizeof(gar_set_buf), "%.1f °C", gar_temp_set_point);

    lv_label_set_text(garageTempLabel, gar_temp_buf);
    lv_obj_align(garageTempLabel, LV_ALIGN_CENTER, 0, -40);

    lv_label_set_text(garSetLabel, gar_set_buf);

 //update heating labels
    // Check if heating is needed AND garage is online
    if (gar_temp_set_point > garageTemp && !isnan(garageTemp)) {
      if (currentMillis - lastGarageHeatLabelUpdate > 500) { // Use currentMillis
        lastGarageHeatLabelUpdate = currentMillis;
        dotCount = (dotCount + 1) % 4; // Use the global dotCount
        String dots = "";
        for (int i = 0; i < dotCount; i++) {
          dots += ".";
        }
        lv_label_set_text(garage_heating_label, ("Heating" + dots).c_str());
      }
    } else {
      lv_label_set_text(garage_heating_label, "");
      dotCount = 0; // Reset dots when off
    }
    
  } else {
    lv_label_set_text(tempLabel, temp_buf);
    lv_obj_center(tempLabel);

    lv_label_set_text(setLabel, set_buf);


    if (lv_disp_get_scr_act(NULL) == menu_screen) {
      char off_buf[32], on_buf[32], gar_off_buf[32], gar_on_buf[32];
      snprintf(off_buf, sizeof(off_buf), "Off Time: %d min", off_time);
      snprintf(on_buf,  sizeof(on_buf),  "On Time: %d min", on_time);

      lv_label_set_text(offTimeLabel, off_buf);
      lv_obj_align(offTimeLabel, LV_ALIGN_CENTER, 0, -120);

      lv_label_set_text(onTimeLabel, on_buf);
      lv_obj_align(onTimeLabel, LV_ALIGN_CENTER, 0, -30);

      snprintf(gar_off_buf, sizeof(gar_off_buf), "Off Time: %d min", gar_off_time);
      snprintf(gar_on_buf,  sizeof(gar_on_buf),  "On Time: %d min", gar_on_time);

      lv_label_set_text(garageOffTimeLabel, gar_off_buf);
      lv_obj_align(garageOffTimeLabel, LV_ALIGN_CENTER, 0, 110);

      lv_label_set_text(garageOnTimeLabel, gar_on_buf);
      lv_obj_align(garageOnTimeLabel, LV_ALIGN_CENTER, 0, 190);
    }
  }
  // === 10. NON-BLOCKING WIFI RECONNECT CHECK ===
  if (currentMillis - lastWifiCheck > WIFI_CHECK_INTERVAL) {
    lastWifiCheck = currentMillis;
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Hub WiFi disconnected. Attempting to reconnect...");
      WiFi.begin(ssid, pass);
    }
  }
}