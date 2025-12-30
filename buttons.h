//buttons.h
#pragma once


#ifndef BUTTONS_H
#define BUTTONS_H

#include "globals.h"

// Callback to increase temperature set point
void up_btn_cb(lv_event_t * e);

// Callback to decrease temperature set point
void down_btn_cb(lv_event_t * e);


// Callback to increase garage temperature set point
void up_btn_gar_cb(lv_event_t * e);


// Callback to decrease garage temperature set point
void down_btn_gar_cb(lv_event_t * e);


// Increase off-time (main system)
void off_up_btn(lv_event_t * e);


// Decrease off-time (main system)
void off_down_btn(lv_event_t * e);


// Increase on-time (main system)
void on_up_btn(lv_event_t * e);


// Decrease on-time (main system)
void on_down_btn(lv_event_t * e);


// Increase off-time (garage)
void gar_off_up_btn(lv_event_t * e);


// Decrease off-time (garage)
void gar_off_down_btn(lv_event_t * e);


// Increase on-time (garage)
void gar_on_up_btn(lv_event_t * e);


// Decrease on-time (garage)
void gar_on_down_btn(lv_event_t * e);





// Callback for menu button press
void menu_btn_cb(lv_event_t * e);


// Callback to go back to main screen
void back_to_main_cb(lv_event_t * e);

// Callback to go to garage screen
void gar_btn_cb(lv_event_t * e);


#endif // BUTTONS_H