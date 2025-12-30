IoT Smart Thermostat Hub (Arduino Giga R1)
A custom-built, networked home automation system designed to control residential heating (boiler) systems.

This project implements a central "Hub" thermostat using the Arduino Giga R1 WiFi and the Giga Display Shield. It features a responsive touchscreen interface built with LVGL, automated day/night scheduling, and UDP network communication to manage a secondary remote thermostat (Garage Unit).

![IMG_2008](https://github.com/user-attachments/assets/8a10776c-571d-4681-8674-cde96e3940c7)
![IMG_2007](https://github.com/user-attachments/assets/d36af019-0065-4443-b744-3145bab04f7c)
![IMG_2006](https://github.com/user-attachments/assets/26628a1b-7104-4982-bbfa-ab46dbb29088)


Touchscreen GUI: A custom interface built with the LVGL library allows users to view current temperatures, adjust setpoints, and toggle settings.

Networked Control (UDP): The Hub acts as a server, communicating wirelessly via UDP to a remote Garage thermostat. It sends setpoints/timers and receives live temperature telemetry.

Hysteresis & Cycle Logic: Implements a custom control algorithm with a "Dead Band" to prevent rapid boiler cycling, along with configurable "On/Off" soak timers.

Automated Scheduling: Features automatic switching between "Day" and "Night" temperature profiles based on real-time NTP clock data.

Safety & Fail-safes: Includes a "Watchdog" timer that detects if the remote sensor goes offline (timeout > 60s) and flags the status on the UI.

Non-Blocking Architecture: Utilizes millis() timers for WiFi reconnection, sensor reading, and UI updates to ensure the interface remains responsive without delay() blocking.



Hardware:


Microcontroller: Arduino Giga R1 WiFi

Display: Arduino Giga Display Shield (Touch enabled)

Sensors: DHT Sensor (Temperature/Humidity) 

Actuators: 5V/12V Relay Module (Boiler control) 



Software & Libraries:


This project is written in C++ and utilizes the following libraries:
lvgl
Arduino_GigaDisplay_GFX & Arduino_GigaDisplayTouch
WiFi & WiFiUDP (Networking) 
NTPClient (Time synchronization) 
DHT (Sensor reading)



Setup & Installation

Hardware: Mount the Giga Display Shield onto the Giga R1. Connect the Relay to the defined output pin and the DHT sensor to the input pin.

WiFi Config: Update the secrets.h or globals.h file with your SSID and Password.

Libraries: Install the required libraries via the Arduino Library Manager.

Upload: Flash Basement_thermostat_HUB.ino to the board.
