# TRMNL 7.5" E-Ink Desktop Weather Station

A custom firmware for the [TRMNL 7.5 Inch DIY Kit](https://www.seeedstudio.com/TRMNL-7-5-Inch-OG-DIY-Kit-p-6481.html) from Seeed Studio. This project transforms your E-Ink display into a dedicated desktop weather station that provides daily forecasts and on-demand hourly updates while maximizing battery life via deep sleep.

## ✨ Features

* **Daily Forecast:** Automatically wakes up every day at 4:00 AM to fetch and display a current and 8-day weather report.
* **On-Demand Hourly View:** Pressing **Button 3** triggers an immediate refresh, showing the current weather and a detailed forecast for the next 8 hours.
* **Power Efficient:** The device remains in "Deep Sleep" mode for the majority of the day to conserve battery.
* **Temporary Override:** After an on-demand refresh (Button 3), the device stays active for 2 minutes before reverting to the standard display and returning to sleep.
* **Data Source:** Powered by the [OpenWeather One Call API 3.0](https://openweathermap.org/api).

---

## 🛠 Prerequisites

### 1. Hardware
* **Device:** TRMNL 7.5" BYOD E-Ink Kit (ESP32-based).
* **Environment:** Programmed using the **Arduino IDE**.

### 2. API Key
You must have an OpenWeather account to use this project:
1.  Create a free account at [OpenWeatherMap](https://openweathermap.org/api).
2.  Subscribe to the **One Call API 3.0**. 
3.  *Note:* The "Free" tier allows up to 1,000 calls per day, which is more than enough for this station's daily/manual updates.

---

## ⚙️ Setup & Installation

1.  **Clone the Repository:** Download these project files to your local machine.
2.  **Install Dependencies:** Ensure you have the necessary boards (ESP32) and libraries for the TRMNL E-Ink display installed in your Arduino IDE.
3.  **Create Secrets File:** For security, your private credentials are not stored in the main sketch. You **must** create a file named `secrets.h` in the same folder as your `.ino` sketch.

### secrets.h Template
Copy the code below into your `secrets.h` file and update it with your specific details:

```cpp
#ifndef SECRETS_H
#define SECRETS_H

// WiFi Credentials
const char* SECRET_SSID = "your_wifi_name";
const char* SECRET_PASS = "your_wifi_password";

// Weather API Settings
const char* SECRET_API_KEY = "your_open_weather_api_key";
const float LAT = 33.3226321;   // Replace with your Latitude
const float LON = -118.3661344; // Replace with your Longitude

// Time Zone Settings
const long gmtOffset_sec = -28800;   // Example: PST (California) is -28800
const int daylightOffset_sec = 3600; // 1 hour for DST (0 if not applicable)

#endif
```

---

## 📝 Current Limitations
* **Wind Data:** The current version of the display layout does not include wind speed or direction.
* **History:** Historical weather data is not retrieved; the focus is strictly on current and future forecasts.

---

## 🚀 Usage
* **Daily:** The screen updates at 4:00 AM.
* **Manual:** Press **Button 3** at any time to see the 8-hour outlook. The screen will stay on this view for 120 seconds before going back to the daily view and sleeping.
