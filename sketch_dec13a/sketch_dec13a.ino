#include <TFT_eSPI.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h> // Include the standard time library
#include "driver.h" // Include the custom pinout file
#include "weather_icons.h" // Include your new icon library
#include "secrets.h" // ssh! its a secret

// This variable survives deep sleep!
RTC_DATA_ATTR bool showHourlyMode = false;

// ---- Display driver ----
TFT_eSPI display = TFT_eSPI();
EPaper epaper;

// ---- Centered text helper (TFT_eSPI compatible) ----
void drawCenteredText(const char* text, int y, const GFXfont* font) {
  display.setFreeFont(font); 
  display.setTextDatum(MC_DATUM); 
  display.drawString(text, display.width() / 2, y);
}

String getDayName(time_t unixTime) {
  struct tm *timeInfo;
  time_t localTime = unixTime;
  
  // Note: Since we already set the offset in configTime, 
  // the system knows how to handle raw timestamps if we use localtime()
  timeInfo = localtime(&localTime);
  
  char dayBuf[10];
  // %a gives abbreviated day (Mon, Tue)
  // %A gives full day (Monday, Tuesday)
  strftime(dayBuf, 10, "%a", timeInfo); 
  
  return String(dayBuf);
}

void goToSleepUntil4AM() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    ESP.restart(); // Restart if time sync failed
  }

  // Calculate seconds until 4 AM tomorrow
  int hours_to_sleep = (24 + 4 - timeinfo.tm_hour) % 24;
  int minutes_to_sleep = (60 - timeinfo.tm_min) % 60;
  
  // If it's currently 4:05 AM, hours_to_sleep will be 23.
  // Convert to total seconds
  long total_sleep_seconds = (hours_to_sleep * 3600) + (minutes_to_sleep * 60);

  Serial.printf("Sleeping for %ld seconds until 4 AM...\n", total_sleep_seconds);
  
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  esp_sleep_enable_ext0_wakeup(GPIO_NUM_2, 0); 
  esp_sleep_enable_timer_wakeup(total_sleep_seconds * 1000000ULL);
  esp_deep_sleep_start();
}

void prepareReturnToNormal() {
  showHourlyMode = false; // Next time it wakes up, it will do the 8-day view
  
  // Sleep for 120 seconds (2 minutes)
  esp_sleep_enable_timer_wakeup(120 * 1000000ULL); 
  
  WiFi.disconnect(true);
  esp_deep_sleep_start();
}

void drawDashboard(JsonDocument& doc) {
  // --- TOP LEFT: Main Box (Forecast for Today) ---
  epaper.drawRect(20, 20, 300, 350, TFT_BLACK); // Bordered Rectangle
  
  // Icon for Today
  int mainConditionID = doc["daily"][0]["weather"][0]["id"];
  String mainWeather = doc["daily"][0]["weather"][0]["main"];
  drawWeatherIcon(epaper, 170, 120, 3.5, mainWeather, mainConditionID); 

  // High/Low Temp
  int high = doc["daily"][0]["temp"]["max"];
  int low = doc["daily"][0]["temp"]["min"];
  String tempStr = String(high) + "/" + String(low);

  // --- Inside Today's Box logic ---
  int boxCenterX = 20 + (300 / 2); // Center of the 300px wide box
  int tempY = 280;

  epaper.setTextDatum(BC_DATUM); // Anchor text at the Bottom-Center
  epaper.drawString(tempStr, boxCenterX, tempY, 4); 
  epaper.setTextDatum(TL_DATUM); // Reset to default for other drawings
  //epaper.drawString(tempStr, 170, 280, 4); // Centered in box roughly

  // --- TOP RIGHT: Date & Day ---
  struct tm timeinfo;
  getLocalTime(&timeinfo);
  char dateBuf[50];
  char dayBuf[50];
  
  strftime(dateBuf, 50, "%B %d, %Y", &timeinfo); // December 30, 2026
  strftime(dayBuf, 50, "%A", &timeinfo);         // Monday
  
  epaper.drawString(dateBuf, 350, 50, 4);
  epaper.drawString(dayBuf, 350, 110, 4);

  // --- BOTTOM ROW: 8 Day Forecast ---
  for (int i = 0; i < 8; i++) {
    int x = 40 + (i * 95);
    int y = 400;
    
    // Day Abbreviation
    time_t dt = doc["daily"][i]["dt"];
    epaper.drawString(getDayName(dt), x + 25, y - 30, 2);
    
    // Small Box
    epaper.drawRect(x, y, 80, 70, TFT_BLACK);
    int conditionID = doc["daily"][i]["weather"][0]["id"];
    // Small Icon
    String dayWeather = doc["daily"][i]["weather"][0]["main"];
    drawWeatherIcon(epaper, x + 40, y + 25, 1.0, dayWeather, conditionID);
    
    // Small High/Low
    int dHigh = doc["daily"][i]["temp"]["max"];
    int dLow = doc["daily"][i]["temp"]["min"];
    String dTemp = String(dHigh) + "/" + String(dLow);

    // --- Inside the 8-Day Loop ---
    //int x = 40 + (i * 95);
    int boxWidth = 80;
    int centerX = x + (boxWidth / 2);
    int textY = y + 65; // Positioned near bottom of small box

    epaper.setTextDatum(BC_DATUM); 
    epaper.drawString(dTemp, centerX, textY, 1);
    epaper.setTextDatum(TL_DATUM); // Always reset!
    //epaper.drawString(dTemp, x + 10, y + 50, 1);
  }
}

void drawHourlyView(JsonDocument& doc) {
  //epaper.fillScreen(TFT_WHITE);
  
  // --- 1. Top Section: Current Weather ---
  float currentTemp = doc["current"]["temp"];
  String currentType = doc["current"]["weather"][0]["main"];
  int currentID = doc["current"]["weather"][0]["id"];
  
  // Icon centered at top
  drawWeatherIcon(epaper, 400, 120, 4.0, currentType, currentID);
  
  // Temp directly below icon
  epaper.setTextDatum(TC_DATUM); // Top Center
  epaper.drawString(String((int)currentTemp) + "°F", 400, 240, 6);
  epaper.drawString("CURRENTLY", 400, 310, 2);

  // --- 2. Bottom Section: 8-Hour Forecast ---
  for (int i = 0; i < 8; i++) {
    // We start at index i+1 to get the NEXT hours, not the current one
    JsonObject hourData = doc["hourly"][i + 1];
    
    int x = 40 + (i * 95);
    int y = 430; // Anchor for the bottom row
    
    // Fix Time String (Format: 4PM, 5PM...)
    time_t hrTime = hourData["dt"];
    struct tm *tmp = localtime(&hrTime);
    char hrBuf[10];
    strftime(hrBuf, 10, "%I%p", tmp); // %I is 12hr, %p is AM/PM

    epaper.setTextDatum(BC_DATUM);
    epaper.drawString(hrBuf, x + 40, y - 85, 2);
    
    // Draw small box
    epaper.drawRect(x, y - 80, 80, 100, TFT_BLACK);
    
    // Get hourly values safely
    String hType = hourData["weather"][0]["main"] | "Clear";
    //Serial.println("Hourtemp: " + hourData["temp"]);
    int hID = hourData["weather"][0]["id"] | 800;
    float hTempRaw = hourData["temp"] | 0.0; 
    int hTemp = (int)hTempRaw;
    drawWeatherIcon(epaper, x + 40, y - 50, 0.8, hType, hID);
    epaper.drawString(String(hTemp) + "°", x + 40, y - 5, 2);
  }
  
  epaper.update();
}

bool fetchWeatherData(JsonDocument& doc) {
  if (WiFi.status() != WL_CONNECTED) return false;

  HTTPClient http;
  // Construct URL
  String url = "https://api.openweathermap.org/data/3.0/onecall?";
  url += "lat=" + String(LAT);
  url += "&lon=" + String(LON);
  url += "&exclude=minutely,alerts"; // Exclude what we don't need
  url += "&appid=" + String(SECRET_API_KEY);
  url += "&units=imperial";

  Serial.println("Requesting: " + url);
  http.begin(url);
  int httpCode = http.GET();

  if (httpCode == 200) {
    // 1. Define Filter to save RAM
    JsonDocument filter;
    // Current Weather
    filter["current"]["temp"] = true;
    filter["current"]["weather"][0]["main"] = true;
    filter["current"]["weather"][0]["id"] = true;

    // Daily Forecast (Wildcard: captures all days in the array)
    filter["daily"][0]["dt"] = true;
    filter["daily"][0]["temp"]["max"] = true;
    filter["daily"][0]["temp"]["min"] = true;
    filter["daily"][0]["weather"][0]["main"] = true;
    filter["daily"][0]["weather"][0]["id"] = true;

    // Hourly Forecast (Wildcard: captures all hours in the array)
    filter["hourly"][0]["dt"] = true;
    filter["hourly"][0]["temp"] = true;
    filter["hourly"][0]["weather"][0]["main"] = true;
    filter["hourly"][0]["id"] = true;

    // 2. Deserialize directly from the stream
    DeserializationError error = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));

    if (!error) {
      http.end();
      return true; // Success!
    } else {
      Serial.print("JSON Error: ");
      Serial.println(error.f_str());
    }
  } else {
    Serial.print("HTTP Error: ");
    Serial.println(httpCode);
  }

  http.end();
  return false;
}

void setup() {
  Serial.begin(115200);
  esp_sleep_wakeup_cause_t wakeup_reason = esp_sleep_get_wakeup_cause();

  if (wakeup_reason == ESP_SLEEP_WAKEUP_EXT0) {
    showHourlyMode = true;  // Button pressed: show 8-hour view
  } else if (wakeup_reason == ESP_SLEEP_WAKEUP_TIMER) {
    showHourlyMode = false; // 4 AM: Reset to 8-day view
  }

  epaper.begin();
  epaper.fillScreen(TFT_WHITE);

  // Connect using the names from secrets.h
  WiFi.begin(SECRET_SSID, SECRET_PASS);

  Serial.print("Connecting to WiFi");
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  // Draw Battery in the bottom left corner
  drawBattery(epaper, 650, 10, TFT_BLACK);

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected!");
    drawWifiStatus(epaper, 700, 10, true);
    // --- NEW: Sync Time ---
    Serial.print("Syncing time...");
    configTime(gmtOffset_sec, daylightOffset_sec, "pool.ntp.org");
   
    // Wait for time to actually update (it takes a moment)
    struct tm timeinfo;
    while(!getLocalTime(&timeinfo)){
      Serial.print(".");
      delay(100);
    }
    Serial.println("\nTime Synced!");
    
    // Debug: Print current time to ensure it works
    Serial.println(&timeinfo, "%A, %B %d %Y %H:%M:%S");

    JsonDocument doc; // Ensure you have enough memory for the weather JSON
    bool apiSuccess = fetchWeatherData(doc);
    drawApiStatus(epaper, 740, 10, apiSuccess);
    if (apiSuccess) {
      if (showHourlyMode) {
        drawHourlyView(doc);
        // Wait 2 minutes, then flip back to daily mode and sleep
        // Note: Keeping e-paper awake for 2 mins uses battery. 
        // Better: Update screen, set timer for 2 mins, then sleep.
        prepareReturnToNormal(); 
      } else {
        drawDashboard(doc);
        epaper.update();  // Explicit update required for E-Paper displays
        delay(5000); // Give e-paper time to finish the physical refresh
        //if(!Serial) {  
        goToSleepUntil4AM();
        //}
      }
    }

  } else {
    drawWifiStatus(epaper, 700, 10, false);
    epaper.update();  // Explicit update required for E-Paper displays
    delay(5000); // Give e-paper time to finish the physical refresh
  }
  //epaper.update();  // Explicit update required for E-Paper displays
  //delay(5000); // Give e-paper time to finish the physical refresh
  //if(!Serial) { // don't sleep if programming
  //  goToSleepUntil4AM();
  //}
}

void loop() {
  // Static display
}
