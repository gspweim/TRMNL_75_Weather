TRMNL 7.5 BYOD E-INK from Seeed Studios
https://www.seeedstudio.com/TRMNL-7-5-Inch-OG-DIY-Kit-p-6481.html

This project is for programming the TRMNL 7.5 BYOD to retreive weather data and act as a desktop weather station
The E-ink will then update with a current and 8 day weather report every day at 4am, then send itself into deep sleep to conserve battery.
If you press button 3 on the device, it will retreive the current weather, along with the data for the next 8 hours.
It will display that for two minutes, then go back to the normal display and set itself to deep sleep.

Currently the project does not display wind information.

It calls the One Call API 3.0 at https://openweathermap.org/api. You will need to create an account there to get the api key. The account is free if you stay under 1000 api calls.

It is coded in Arduino as a sketch in the Arduino ide.
You will need to create a secrets.h file to store your private information, its format is
secrets.h
#ifndef SECRETS_H
#define SECRETS_H
// WiFi Credentials
const char* SECRET_SSID = "yourssid";
const char* SECRET_PASS = "yourpass";
// Weather API Key
const char* SECRET_API_KEY = "yourapikeyforopenweathermap.org";
const float LAT = YOUR_LAT_LIKE_33.3226321;
const float LON = YOUR_LON_LIKE_-118.3661344;
// time settings
const long  gmtOffset_sec = -28800;  // Example for PST (California)
const int   daylightOffset_sec = 3600; // 1 hour for DST

