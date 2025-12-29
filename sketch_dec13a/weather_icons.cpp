#include "weather_icons.h"

void drawSun(EPaper &display, int x, int y, float scale, uint16_t color) {
  int r = 15 * scale;
  display.fillCircle(x, y, r, color);
  for (int i = 0; i < 360; i += 45) {
    float angle = i * DEG_TO_RAD;
    int x0 = x + cos(angle) * (r + 2 * scale);
    int y0 = y + sin(angle) * (r + 2 * scale);
    int x1 = x + cos(angle) * (r + 8 * scale);
    int y1 = y + sin(angle) * (r + 8 * scale);
    display.drawLine(x0, y0, x1, y1, color);
  }
}

void drawCloud(EPaper &display, int x, int y, float scale, uint16_t color, bool fill) {
  int r = 10 * scale; 
  
  if (fill) {
    // --- FILLED MODE (Standard) ---
    // Just draw the shape solid
    display.fillCircle(x - 12 * scale, y, r * 0.8, color); // Left puff
    display.fillCircle(x + 12 * scale, y, r * 0.8, color); // Right puff
    display.fillCircle(x, y - 5 * scale, r * 1.2, color);  // Top puff
    display.fillRect(x - 12 * scale, y, 24 * scale, r * 0.8, color); // Flat bottom
  } 
  else {
    // --- OUTLINE MODE (The Fix) ---
    // 1. Draw a larger SOLID cloud in the outline color (Black)
    int thick = 3 * scale; // Border thickness
    if (thick < 2) thick = 2; // Minimum thickness
    
    // Draw the "Border" layer (Standard size + thickness)
    display.fillCircle(x - 12 * scale, y, (r * 0.8) + thick, color);
    display.fillCircle(x + 12 * scale, y, (r * 0.8) + thick, color);
    display.fillCircle(x, y - 5 * scale, (r * 1.2) + thick, color);
    display.fillRect(x - 12 * scale, y, 24 * scale, (r * 0.8) + thick, color);

    // 2. Draw the "Mask" layer in WHITE to cut out the center
    // We assume the background is white.
    uint16_t bg = TFT_WHITE; 
    
    display.fillCircle(x - 12 * scale, y, r * 0.8, bg);
    display.fillCircle(x + 12 * scale, y, r * 0.8, bg);
    display.fillCircle(x, y - 5 * scale, r * 1.2, bg);
    display.fillRect(x - 12 * scale, y, 24 * scale, r * 0.8, bg);
  }
}

void drawRainCloud(EPaper &display, int x, int y, float scale, uint16_t color) {
  drawCloud(display, x, y, scale, color, true);
  for (int i = -10; i <= 10; i += 10) {
    display.drawLine(x + i*scale, y + 10*scale, x + (i-2)*scale, y + 18*scale, color);
  }
}

void drawDrizzleCloud(EPaper &display, int x, int y, float scale, uint16_t color) {
  drawCloud(display, x, y, scale, color, false);
  for (int i = -10; i <= 10; i += 10) {
    display.drawLine(x + i*scale, y + 10*scale, x + (i-2)*scale, y + 18*scale, color);
  }
}

void drawSnowflake(EPaper &display, int x, int y, float scale, uint16_t color) {
  int radius = 20 * scale;
  int barbLength = 6 * scale;
  for (int i = 0; i < 6; i++) {
    float angle = (i * 60) * DEG_TO_RAD;
    int xEnd = x + cos(angle) * radius;
    int yEnd = y + sin(angle) * radius;
    display.drawLine(x, y, xEnd, yEnd, color);
    float positions[] = {0.5, 0.8};
    for (float pos : positions) {
      int bx = x + cos(angle) * (radius * pos);
      int by = y + sin(angle) * (radius * pos);
      float barbAngle1 = angle + (45 * DEG_TO_RAD);
      float barbAngle2 = angle - (45 * DEG_TO_RAD);
      display.drawLine(bx, by, bx + cos(barbAngle1) * barbLength, by + sin(barbAngle1) * barbLength, color);
      display.drawLine(bx, by, bx + cos(barbAngle2) * barbLength, by + sin(barbAngle2) * barbLength, color);
    }
  }
}

void drawPartlyCloudy(EPaper &display, int x, int y, float scale, uint16_t color) {
  // 1. Draw the Sun slightly offset to the top right
  drawSun(display, x + (10 * scale), y - (10 * scale), scale * 0.8, color);

  // 2. Draw a Cloud with a WHITE fill to "erase" the sun behind it
  // Then draw the BLACK outline on top
  drawCloud(display, x, y, scale, TFT_WHITE, true);  // The Mask
  drawCloud(display, x, y, scale, color, false);    // The Outline
}

// ---- Draw Box Helper ----
// isFilled: true for solid box, false for outline
void drawBox(EPaper &display, int x, int y, int w, int h, uint16_t color, bool isFilled) {
  if (isFilled) {
    display.fillRect(x, y, w, h, color);
  } else {
    display.drawRect(x, y, w, h, color);
  }
}

// ---- Draw Circle Helper ----
// isFilled: true for solid circle, false for outline
void drawCircle(EPaper &display, int x, int y, int r, uint16_t color, bool isFilled) {
  if (isFilled) {
    display.fillCircle(x, y, r, color);
  } else {
    display.drawCircle(x, y, r, color);
  }
}

// some status icons for wifi and api 

void drawWifiStatus(EPaper &display, int x, int y, bool success) {
  int w = 6;  // Width of bar
  int gap = 4;
  uint16_t color = TFT_BLACK;

  if (success) {
    // Draw 3 bars of increasing height
    display.fillRect(x,            y + 16, w, 4, color); // Low
    display.fillRect(x + w + gap,  y + 8,  w, 12, color); // Med
    display.fillRect(x + 2*(w+gap),y,      w, 20, color); // High
  } else {
    // Draw an X
    display.drawLine(x, y, x + 20, y + 20, color);
    display.drawLine(x + 20, y, x, y + 20, color);
  }
}

void drawApiStatus(EPaper &display, int x, int y, bool success) {
  // Reuse our existing cloud function, usually smaller scale
  drawCloud(display, x + 15, y + 10, 1.0, TFT_BLACK, false); 

  if (success) {
    // Draw a Checkmark inside/over the cloud
    // (V-shape: down short, up long)
    display.drawLine(x + 8, y + 10, x + 14, y + 16, TFT_BLACK);
    display.drawLine(x + 14, y + 16, x + 24, y + 4, TFT_BLACK);
  } else {
    // Draw an Exclamation Mark
    display.drawLine(x + 15, y + 2, x + 15, y + 12, TFT_BLACK); // Vertical
    display.fillCircle(x + 15, y + 16, 2, TFT_BLACK);           // Dot
  }
}

void drawWeatherIcon(EPaper &display, int x, int y, float scale, String type, int conditionID) {
  if (conditionID == 801 || conditionID == 802) {
    // 801: few clouds, 802: scattered clouds
    drawPartlyCloudy(display, x, y, scale, TFT_BLACK);
  } 
  else if (type == "Clear") {
    drawSun(display, x, y, scale, TFT_BLACK);
  } 
  else if (type == "Clouds") {
    drawCloud(display, x, y, scale, TFT_BLACK, false); 
  } 
  else if (type == "Rain"  || type == "Thunderstorm") {
    drawRainCloud(display, x, y, scale, TFT_BLACK);
  } 
  else if (type == "Drizzle") {
    drawRainCloud(display, x, y, scale, TFT_BLACK);
  } 
  else if (type == "Snow") {
    drawSnowflake(display, x, y, scale, TFT_BLACK);
  } 
  else {
    drawCloud(display, x, y, scale, TFT_BLACK, true);
  }
}

void drawBattery(EPaper &display, int x, int y, uint16_t color) {
  // 1. Read the battery voltage
  // The XIAO ESP32-S3 uses a divider: Voltage = (AnalogRead * 2 * 3.3) / 4095
  //pinMode(14, OUTPUT); // trick to force a batter read or something from gemink
  //digitalWrite(14, LOW); // Turn on battery sense
  //delay(10);             // Let voltage stabilize
  
  int raw = analogRead(1);
  
  //digitalWrite(14, HIGH); // Turn off battery sense to save power
  //int raw = analogRead(1); 
  float voltage = (raw / 4095.0) * 2.0 * 3.3 * 1.1; // 1.1 is a calibration factor
  
  // 2. Calculate percentage (4.2V = 100%, 3.3V = 0%)
  int percentage = map(constrain(voltage * 100, 330, 420), 330, 420, 0, 100);

  // 3. Draw Battery Shell
  display.drawRect(x, y, 40, 20, color);     // Body
  display.fillRect(x + 40, y + 5, 3, 10, color); // Terminal tip

  // 4. Fill based on percentage
  int fillWidth = map(percentage, 0, 100, 0, 36);
  display.fillRect(x + 2, y + 2, fillWidth, 16, color);

  // 5. Text label
  display.drawString(String(percentage) + "%", x + 5, y + 25, 1);
}
