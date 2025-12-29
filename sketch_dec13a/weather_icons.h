#ifndef WEATHER_ICONS_H
#define WEATHER_ICONS_H

#include <Arduino.h>
#include <TFT_eSPI.h>

// Pass the epaper object by reference so the functions can draw on it
void drawSun(EPaper &display, int x, int y, float scale, uint16_t color);
void drawCloud(EPaper &display, int x, int y, float scale, uint16_t color, bool fill);
void drawRainCloud(EPaper &display, int x, int y, float scale, uint16_t color);
void drawDrizzleCloud(EPaper &display, int x, int y, float scale, uint16_t color);
void drawSnowflake(EPaper &display, int x, int y, float scale, uint16_t color);
void drawPartlyCloudy(EPaper &display, int x, int y, float scale, uint16_t color);
void drawWeatherIcon(EPaper &display, int x, int y, float scale, String type, int conditionID);

// Some helpers for box and circle
void drawBox(EPaper &display, int x, int y, int w, int h, uint16_t color, bool fill);
void drawCircle(EPaper &display, int x, int y, int r, uint16_t color, bool fill);

// Some status icons
// Add these to weather_icons.h
void drawWifiStatus(EPaper &display, int x, int y, bool success);
void drawApiStatus(EPaper &display, int x, int y, bool success);
void drawBattery(EPaper &display, int x, int y, uint16_t color);

#endif