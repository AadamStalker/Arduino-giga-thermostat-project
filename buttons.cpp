//buttons.cpp
#include "globals.h"
#include "buttons.h"


// Callback to increase temperature set point
void up_btn_cb(lv_event_t * e) {
  temp_set_point += 0.5;
}

// Callback to decrease temperature set point
void down_btn_cb(lv_event_t * e) {
  temp_set_point -= 0.5;
}


// Callback to increase garage temperature set point
void up_btn_gar_cb(lv_event_t * e) {
  gar_temp_set_point += 0.5;
}

// Callback to decrease garage temperature set point
void down_btn_gar_cb(lv_event_t * e) {
  gar_temp_set_point -= 0.5;
}


// Increase off-time (main system)
void off_up_btn(lv_event_t * e) {
  off_time += 5;
}

// Decrease off-time (main system)
void off_down_btn(lv_event_t * e) {
  off_time -= 5;
}

// Increase on-time (main system)
void on_up_btn(lv_event_t * e) {
  on_time += 5;
}

// Decrease on-time (main system)
void on_down_btn(lv_event_t * e) {
  on_time -= 5;
}

// Increase off-time (garage)
void gar_off_up_btn(lv_event_t * e) {
  gar_off_time += 5;
}

// Decrease off-time (garage)
void gar_off_down_btn(lv_event_t * e) {
  gar_off_time -= 5;
}

// Increase on-time (garage)
void gar_on_up_btn(lv_event_t * e) {
  gar_on_time += 5;
}

// Decrease on-time (garage)
void gar_on_down_btn(lv_event_t * e) {
  gar_on_time -= 5;
}





// Callback for menu button press
void menu_btn_cb(lv_event_t * e) {              // Build the menu screen
  lv_scr_load(menu_screen);                     // Load it as active screen
  Serial.println("Menu screen loaded");
}


// Callback to go back to main screen
void back_to_main_cb(lv_event_t * e) {
  lv_scr_load(main_screen);         // Rebuild and load the main screen
  Serial.println("Returned to main screen");
}

// Callback to go to garage screen
void gar_btn_cb(lv_event_t * e) {             
  lv_scr_load(garage_screen);
  Serial.println("Returned to garage screen");
}
