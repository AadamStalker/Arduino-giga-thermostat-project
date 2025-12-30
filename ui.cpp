// ui.cpp
#include "globals.h"
#include "ui.h"
#include "buttons.h"


extern const lv_img_dsc_t garage;

// Function to create the main screen UI
void build_main_screen() {

  main_screen = lv_obj_create(NULL);  // Create a new blank screen

  //clock label
  clock_label = lv_label_create(main_screen);
  lv_obj_center(clock_label);
  lv_label_set_text(clock_label,"00:00");
  lv_obj_set_style_text_font(clock_label, &lv_font_montserrat_32, LV_PART_MAIN);
  lv_obj_set_style_text_align(clock_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(clock_label, LV_ALIGN_TOP_MID, 0, 10);  

  // Temperature label
  tempLabel = lv_label_create(main_screen);
  lv_obj_center(tempLabel);
  lv_label_set_text(tempLabel, "-- °C");
  lv_obj_set_style_text_font(tempLabel, &lv_font_montserrat_48, LV_PART_MAIN);
  lv_obj_set_style_text_align(tempLabel, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);

  // Set point label
  setLabel = lv_label_create(main_screen);
  lv_obj_center(setLabel);
  lv_label_set_text(setLabel, "-- °C");
  lv_obj_set_style_text_font(setLabel, &lv_font_montserrat_42, LV_PART_MAIN);
  lv_obj_set_style_text_align(setLabel, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(setLabel, LV_ALIGN_BOTTOM_MID, 0, -20);  

  // heating label
  heating_label = lv_label_create(main_screen);
  lv_obj_center(heating_label);
  lv_label_set_text(heating_label, "");
  lv_obj_set_style_text_font(heating_label, &lv_font_montserrat_32, LV_PART_MAIN);
  lv_obj_set_style_text_align(heating_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(heating_label, LV_ALIGN_BOTTOM_MID, 0, -80);  


  // Up button
  lv_obj_t *btn_up = lv_btn_create(main_screen);
  lv_obj_align(btn_up, LV_ALIGN_BOTTOM_MID, 150, -20);
  lv_obj_set_size(btn_up, 110, 50);
  lv_obj_add_event_cb(btn_up, up_btn_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *label_up = lv_label_create(btn_up);
  lv_label_set_text(label_up, "+");
  lv_obj_center(label_up);
  lv_obj_set_style_text_font(label_up, &lv_font_montserrat_32, LV_PART_MAIN);

  // Down button
  lv_obj_t *btn_down = lv_btn_create(main_screen);
  lv_obj_align(btn_down, LV_ALIGN_BOTTOM_MID, -150, -20);
  lv_obj_set_size(btn_down, 110, 50); 
  lv_obj_add_event_cb(btn_down, down_btn_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *label_down = lv_label_create(btn_down);
  lv_label_set_text(label_down, "-");
  lv_obj_center(label_down);
  lv_obj_set_style_text_font(label_down, &lv_font_montserrat_32, LV_PART_MAIN);

  // Menu button
  lv_obj_t *btn_menu = lv_btn_create(main_screen);
  lv_obj_set_size(btn_menu, 60, 60);
  lv_obj_align(btn_menu, LV_ALIGN_TOP_LEFT, 10, 10);
  lv_obj_add_event_cb(btn_menu, menu_btn_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *label_menu = lv_label_create(btn_menu);
  lv_label_set_text(label_menu, "menu");
  lv_obj_center(label_menu);
  lv_obj_set_style_text_font(label_menu, &lv_font_montserrat_14, LV_PART_MAIN);


  // --- Garage button (top-right corner) ---
  lv_obj_t *btn_gar = lv_btn_create(main_screen);
  lv_obj_set_size(btn_gar, 60, 60);
  lv_obj_align(btn_gar, LV_ALIGN_TOP_RIGHT, -10, 10);  // Align to the top-right with some padding
  lv_obj_add_event_cb(btn_gar, gar_btn_cb, LV_EVENT_CLICKED, NULL);

  // Create the label for the garage button
  lv_obj_t *label_gar = lv_label_create(btn_gar);
  lv_label_set_text(label_gar, "Garage");  // Set label text to "Garage"
  lv_obj_center(label_gar);  // Center the text inside the button
  lv_obj_set_style_text_font(label_gar, &lv_font_montserrat_14, LV_PART_MAIN);

  lv_scr_load(main_screen);  // Load the completed main screen
}



// Function to create the settings/menu screen UI
void create_menu_screen() {
  /*
  Purpose: This function is used to create the menu screen when menu button is clicked
  Param: NA
  Ret: Void
  */

  menu_screen = lv_obj_create(NULL);  // Create a blank screen

  // Title label
  lv_obj_t *label = lv_label_create(menu_screen);
  lv_label_set_text(label, "Settings");
  lv_obj_align(label, LV_ALIGN_TOP_LEFT, 10, 10);
  lv_obj_set_style_text_font(label, &lv_font_montserrat_32, LV_PART_MAIN);

  // basement thermo label
  lv_obj_t *basement_label = lv_label_create(menu_screen);
  lv_label_set_text(basement_label, "Basement:");
  lv_obj_align(basement_label, LV_ALIGN_TOP_MID, 0, 30);
  lv_obj_set_style_text_font(basement_label, &lv_font_montserrat_32, LV_PART_MAIN);\

  //garage thermo label
  lv_obj_t *garage_label = lv_label_create(menu_screen);
  lv_label_set_text(garage_label, "Garage:");
  lv_obj_align(garage_label, LV_ALIGN_CENTER, 0, 50);
  lv_obj_set_style_text_font(garage_label, &lv_font_montserrat_32, LV_PART_MAIN);

  // Back button
  lv_obj_t *btn_back = lv_btn_create(menu_screen);
  lv_obj_set_size(btn_back, 80, 40);
  lv_obj_align(btn_back, LV_ALIGN_BOTTOM_LEFT, 10, -10);
  lv_obj_add_event_cb(btn_back, back_to_main_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *label_back = lv_label_create(btn_back);
  lv_label_set_text(label_back, "Back");
  lv_obj_center(label_back);

  // Off-time label and buttons
  offTimeLabel = lv_label_create(menu_screen);
  lv_label_set_text(offTimeLabel, "off time:");
  lv_obj_center(offTimeLabel);
  lv_obj_align(offTimeLabel, LV_ALIGN_CENTER, -40, -120);

  lv_obj_t *off_time_up_btn = lv_btn_create(menu_screen);
  lv_obj_align(off_time_up_btn, LV_ALIGN_CENTER, 100, -120);
  lv_obj_set_size(off_time_up_btn, 70, 50);
  lv_obj_add_event_cb(off_time_up_btn, off_up_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *off_time_up_label = lv_label_create(off_time_up_btn);
  lv_label_set_text(off_time_up_label, "+");
  lv_obj_center(off_time_up_label);

  lv_obj_t *off_time_down_btn = lv_btn_create(menu_screen);
  lv_obj_align(off_time_down_btn, LV_ALIGN_CENTER, -100, -120);
  lv_obj_set_size(off_time_down_btn, 70, 50);
  lv_obj_add_event_cb(off_time_down_btn, off_down_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *off_time_down_label = lv_label_create(off_time_down_btn);
  lv_label_set_text(off_time_down_label, "-");
  lv_obj_center(off_time_down_label);

  // On-time label and buttons
  onTimeLabel = lv_label_create(menu_screen);
  lv_label_set_text(onTimeLabel, "On time: ");
  lv_obj_align(onTimeLabel, LV_ALIGN_CENTER, 0, -30); 

  lv_obj_t *on_time_up_btn = lv_btn_create(menu_screen);
  lv_obj_align(on_time_up_btn, LV_ALIGN_CENTER, 100, -30);
  lv_obj_set_size(on_time_up_btn, 70, 50);
  lv_obj_add_event_cb(on_time_up_btn, on_up_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *on_time_up_label = lv_label_create(on_time_up_btn);
  lv_label_set_text(on_time_up_label, "+");
  lv_obj_center(on_time_up_label);

  lv_obj_t *on_time_down_btn = lv_btn_create(menu_screen);
  lv_obj_align(on_time_down_btn, LV_ALIGN_CENTER, -100, -30);
  lv_obj_set_size(on_time_down_btn, 70, 50);
  lv_obj_add_event_cb(on_time_down_btn, on_down_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *on_time_down_label = lv_label_create(on_time_down_btn);
  lv_label_set_text(on_time_down_label, "-");
  lv_obj_center(on_time_down_label);



  // Garage Off-time label and buttons
  garageOffTimeLabel = lv_label_create(menu_screen);
  lv_label_set_text(garageOffTimeLabel, "off time:");
  lv_obj_center(garageOffTimeLabel);
  lv_obj_align(garageOffTimeLabel, LV_ALIGN_CENTER, -40, 110);

  lv_obj_t *garage_off_time_up_btn = lv_btn_create(menu_screen);
  lv_obj_align(garage_off_time_up_btn, LV_ALIGN_CENTER, 100, 110);
  lv_obj_set_size(garage_off_time_up_btn, 70, 50);
  lv_obj_add_event_cb(garage_off_time_up_btn, gar_off_up_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *garage_off_time_up_label = lv_label_create(garage_off_time_up_btn);
  lv_label_set_text(garage_off_time_up_label, "+");
  lv_obj_center(garage_off_time_up_label);

  lv_obj_t *garage_off_time_down_btn = lv_btn_create(menu_screen);
  lv_obj_align(garage_off_time_down_btn, LV_ALIGN_CENTER, -100, 110);
  lv_obj_set_size(garage_off_time_down_btn, 70, 50);
  lv_obj_add_event_cb(garage_off_time_down_btn, gar_off_down_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *garage_off_time_down_label = lv_label_create(garage_off_time_down_btn);
  lv_label_set_text(garage_off_time_down_label, "-");
  lv_obj_center(garage_off_time_down_label);

  // Garage On-time label and buttons
  garageOnTimeLabel = lv_label_create(menu_screen);
  lv_label_set_text(garageOnTimeLabel, "On time: ");
  lv_obj_align(garageOnTimeLabel, LV_ALIGN_CENTER, 0, 190); 

  lv_obj_t *garage_on_time_up_btn = lv_btn_create(menu_screen);
  lv_obj_align(garage_on_time_up_btn, LV_ALIGN_CENTER, 100, 190);
  lv_obj_set_size(garage_on_time_up_btn, 70, 50);
  lv_obj_add_event_cb(garage_on_time_up_btn, gar_on_up_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *garage_on_time_up_label = lv_label_create(garage_on_time_up_btn);
  lv_label_set_text(garage_on_time_up_label, "+");
  lv_obj_center(garage_on_time_up_label);

  lv_obj_t *garage_on_time_down_btn = lv_btn_create(menu_screen);
  lv_obj_align(garage_on_time_down_btn, LV_ALIGN_CENTER, -100, 190);
  lv_obj_set_size(garage_on_time_down_btn, 70, 50);
  lv_obj_add_event_cb(garage_on_time_down_btn, gar_on_down_btn, LV_EVENT_CLICKED, NULL);
  lv_obj_t *garage_on_time_down_label = lv_label_create(garage_on_time_down_btn);
  lv_label_set_text(garage_on_time_down_label, "-");
  lv_obj_center(garage_on_time_down_label);
}



void create_garage_screen(){

  garage_screen = lv_obj_create(NULL);  // Create a blank screen

  // Title label
  lv_obj_t *gar_label = lv_label_create(garage_screen);
  lv_label_set_text(gar_label, "Edit Garage Settings");
  lv_obj_align(gar_label, LV_ALIGN_TOP_MID, 0, 20);
  lv_obj_set_style_text_font(gar_label, &lv_font_montserrat_32, LV_PART_MAIN);

  status_label = lv_label_create(garage_screen);
  lv_label_set_text(status_label, "Status:");
  lv_obj_align(status_label, LV_ALIGN_TOP_RIGHT, -35, 12);

  garage_status_dot = lv_obj_create(garage_screen);
  lv_obj_set_size(garage_status_dot, 20, 20);  // size of the dot
  lv_obj_align(garage_status_dot, LV_ALIGN_TOP_RIGHT, -10, 10);
// Make it a circle by setting radius to half size
  lv_obj_set_style_radius(garage_status_dot, LV_RADIUS_CIRCLE, LV_PART_MAIN);
// Set initial color (red for disconnected)
  lv_obj_set_style_bg_color(garage_status_dot, lv_color_hex(0xFF0000), LV_PART_MAIN); // red


  // heating label
  garage_heating_label = lv_label_create(garage_screen);
  lv_obj_center(garage_heating_label);
  lv_label_set_text(garage_heating_label, "");
  lv_obj_set_style_text_font(garage_heating_label, &lv_font_montserrat_32, LV_PART_MAIN);
  lv_obj_set_style_text_align(garage_heating_label, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(garage_heating_label, LV_ALIGN_BOTTOM_MID, 0, -80);  


  // Back button
  lv_obj_t *btn_back = lv_btn_create(garage_screen);
  lv_obj_set_size(btn_back, 80, 40);
  lv_obj_align(btn_back, LV_ALIGN_BOTTOM_LEFT, 10, -10);
  lv_obj_add_event_cb(btn_back, back_to_main_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *label_back = lv_label_create(btn_back);
  lv_label_set_text(label_back, "Back");
  lv_obj_center(label_back);

  garageTempLabel = lv_label_create(garage_screen);
  lv_label_set_text(garageTempLabel, "--");
  lv_obj_set_style_text_font(garageTempLabel, &lv_font_montserrat_48, LV_PART_MAIN);
  lv_obj_align(garageTempLabel, LV_ALIGN_CENTER, 0, 0);

  // Set point label
  garSetLabel = lv_label_create(garage_screen);
  lv_obj_center(garSetLabel);
  lv_label_set_text(garSetLabel, "-- °C");
  lv_obj_set_style_text_font(garSetLabel, &lv_font_montserrat_42, LV_PART_MAIN);
  lv_obj_set_style_text_align(garSetLabel, LV_TEXT_ALIGN_CENTER, LV_PART_MAIN);
  lv_obj_align(garSetLabel, LV_ALIGN_BOTTOM_MID, 0, -20);  

  // Up button
  lv_obj_t *gar_btn_up = lv_btn_create(garage_screen);
  lv_obj_align(gar_btn_up, LV_ALIGN_BOTTOM_MID, 150, -20);
  lv_obj_set_size(gar_btn_up, 110, 50);
  lv_obj_add_event_cb(gar_btn_up, up_btn_gar_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *gar_label_up = lv_label_create(gar_btn_up);
  lv_label_set_text(gar_label_up, "+");
  lv_obj_center(gar_label_up);
  lv_obj_set_style_text_font(gar_label_up, &lv_font_montserrat_32, LV_PART_MAIN);

  // Down button
  lv_obj_t *gar_btn_down = lv_btn_create(garage_screen);
  lv_obj_align(gar_btn_down, LV_ALIGN_BOTTOM_MID, -150, -20);
  lv_obj_set_size(gar_btn_down, 110, 50); 
  lv_obj_add_event_cb(gar_btn_down, down_btn_gar_cb, LV_EVENT_CLICKED, NULL);

  lv_obj_t *gar_label_down = lv_label_create(gar_btn_down);
  lv_label_set_text(gar_label_down, "-");
  lv_obj_center(gar_label_down);
  lv_obj_set_style_text_font(gar_label_down, &lv_font_montserrat_32, LV_PART_MAIN);

}