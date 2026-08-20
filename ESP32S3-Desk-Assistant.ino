#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include "time.h"

// --- HARDWARE CONFIGURATION ---
#define SDA_PIN 8
#define SCL_PIN 9
#define TOUCH_PIN 4
#define RGB_BUILTIN_PIN 48

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- PLACEHOLDER USER CREDENTIALS ---
const char* ssid = "YOUR_WIFI_SSID";          
const char* password = "YOUR_WIFI_PASSWORD"; 
String apiKey = "YOUR_OPENWEATHERMAP_API_KEY";
String city = "YourCity"; 
String countryCode = "YourCountryCode"; // e.g., "US", "PK", "UK"
String userName = "Developer";           // Placeholder name for greeting

// NTP Server Settings (UTC Offset in seconds)
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 18000; // Adjust for your time zone (e.g., PKT = UTC+5 = 18000s)
const int   daylightOffset_sec = 0;

// --- SYSTEM STATE ---
int currentMode = 0; // 0:Greeting, 1:Clock, 2:Smile(Anim), 3:Weather, 4:System, 5:Network, 6:Sleep(Anim)
bool lastTouch = false;
int animFrame = 0;
int zzzY = 0;

unsigned long lastWeatherUpdate = 0;
const unsigned long weatherInterval = 600000; // 10 minutes

float weatherTemp = 0.0;
int weatherHumidity = 0;
String weatherMain = "Loading...";

// --- API & TIME FETCHING ---
void fetchWeather() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    WiFiClient client;
    
    String url = "http://api.openweathermap.org/data/2.5/weather?q=" + city + "," + countryCode + "&units=metric&appid=" + apiKey;
    
    http.begin(client, url);
    int httpCode = http.GET();

    if (httpCode == 200) {
      String payload = http.getString();
      DynamicJsonDocument doc(1024);
      DeserializationError error = deserializeJson(doc, payload);

      if (!error) {
        weatherTemp = doc["main"]["temp"];
        weatherHumidity = doc["main"]["humidity"];
        weatherMain = doc["weather"][0]["main"].as<String>();
      } else {
        weatherMain = "JSON Err";
      }
    } else if (httpCode == 401) {
      weatherMain = "Key Unactive";
    } else {
      weatherMain = "Err " + String(httpCode);
    }
    http.end();
  } else {
    weatherMain = "No Wi-Fi";
  }
}

void setup() {
  Serial.begin(115200);

  #ifdef RGB_BUILTIN
    neopixelWrite(RGB_BUILTIN, 0, 0, 0);
  #endif
  pinMode(RGB_BUILTIN_PIN, OUTPUT);
  digitalWrite(RGB_BUILTIN_PIN, LOW);

  pinMode(TOUCH_PIN, INPUT);

  Wire.begin(SDA_PIN, SCL_PIN);
  if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for(;;);
  }

  Wire.setClock(400000);
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 20);
  display.println("Connecting Wi-Fi...");
  display.display();

  WiFi.begin(ssid, password);
  int timeout = 0;
  while (WiFi.status() != WL_CONNECTED && timeout < 15) {
    delay(500);
    timeout++;
  }

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  fetchWeather();
}

// --- DRAWING PRIMITIVES ---
void drawEyeOpen(int x, int y, int radius) {
  display.fillCircle(x, y, radius, SSD1306_WHITE);
  display.fillCircle(x + 3, y - 3, radius / 3, SSD1306_BLACK);
}

// --- PAGE 0: TIME-BASED GREETING ---
void drawGreetingPage() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  
  struct tm timeinfo;
  String greeting = "Hello";
  
  if(getLocalTime(&timeinfo)) {
    int hour = timeinfo.tm_hour;
    if (hour >= 5 && hour < 12) {
      greeting = "Good Morning";
    } else if (hour >= 12 && hour < 17) {
      greeting = "Good Afternoon";
    } else if (hour >= 17 && hour < 22) {
      greeting = "Good Evening";
    } else {
      greeting = "Good Night";
    }
  }

  display.setTextSize(1);
  display.setCursor(10, 15);
  display.println(greeting);
  
  display.setTextSize(2);
  display.setCursor(10, 32);
  display.println(userName);
  
  display.display();
}

// --- PAGE 1: DIGITAL CLOCK ---
void drawClockPage() {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  
  struct tm timeinfo;
  display.setTextSize(1);
  display.setCursor(18, 5);
  display.println("=== DIGITAL CLOCK ===");

  if(getLocalTime(&timeinfo)) {
    char timeStr[10];
    char dateStr[20];
    
    sprintf(timeStr, "%02d:%02d:%02d", timeinfo.tm_hour, timeinfo.tm_min, timeinfo.tm_sec);
    strftime(dateStr, sizeof(dateStr), "%a, %b %d %Y", &timeinfo);
    
    display.setTextSize(2);
    display.setCursor(16, 25);
    display.println(timeStr);
    
    display.setTextSize(1);
    display.setCursor(14, 48);
    display.println(dateStr);
  } else {
    display.setTextSize(1);
    display.setCursor(20, 30);
    display.println("Syncing Time...");
  }

  display.display();
}

// --- PAGE 2: ANIMATED SMILING FACE ---
void animSmiling() {
  display.clearDisplay();
  int offset = (animFrame % 6 < 3) ? 0 : 2;

  if (animFrame % 20 == 0 || animFrame % 20 == 1) { // Blink animation
    display.drawFastHLine(26, 28 + offset, 24, SSD1306_WHITE);
    display.drawFastHLine(78, 28 + offset, 24, SSD1306_WHITE);
  } else {
    drawEyeOpen(38, 28 + offset, 12);
    drawEyeOpen(90, 28 + offset, 12);
  }

  display.drawCircleHelper(64, 38 + offset, 8, 4 | 8, SSD1306_WHITE);
  display.display();
  animFrame++;
  delay(60);
}

// --- PAGE 3: WEATHER MONITOR ---
void drawWeatherPage() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("=== WEATHER MONITOR ===");
  display.setCursor(0, 18);
  display.print("City:     "); display.println(city);
  display.setCursor(0, 32);
  display.printf("Temp:     %.1f C\n", weatherTemp);
  display.setCursor(0, 44);
  display.printf("Humidity: %d %%\n", weatherHumidity);
  display.setCursor(0, 56);
  display.print("Cond:     "); display.println(weatherMain);
  display.display();
}

// --- PAGE 4: SYSTEM STATS ---
void drawSystemPage() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("=== ESP32-S3 STATS ===");
  display.setCursor(0, 18);
  display.printf("Free RAM: %d KB\n", ESP.getFreeHeap() / 1024);
  display.setCursor(0, 32);
  display.printf("Uptime:   %lu sec\n", millis() / 1000);
  display.setCursor(0, 46);
  display.printf("CPU Freq: %d MHz\n", ESP.getCpuFreqMHz());
  display.display();
}

// --- PAGE 5: NETWORK INFO ---
void drawNetworkPage() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("=== NETWORK INFO ===");
  display.setCursor(0, 18);
  display.print("SSID: "); display.println(WiFi.SSID());
  display.setCursor(0, 32);
  display.print("IP:   "); display.println(WiFi.localIP().toString().c_str());
  display.setCursor(0, 46);
  display.printf("RSSI: %d dBm\n", WiFi.RSSI());
  display.display();
}

// --- PAGE 6: ANIMATED SLEEPING FACE ---
void animSleeping() {
  display.clearDisplay();

  display.drawCircleHelper(38, 28, 10, 4 | 8, SSD1306_WHITE);
  display.drawCircleHelper(90, 28, 10, 4 | 8, SSD1306_WHITE);
  display.drawCircle(64, 42, 3, SSD1306_WHITE);

  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  int z1 = 20 - zzzY;
  int z2 = 12 - zzzY;

  if (z1 > 2) { display.setCursor(98, z1); display.print("z"); }
  if (z2 > 2) { display.setCursor(106, z2); display.print("Z"); }

  zzzY = (zzzY + 1) % 18;

  display.display();
  delay(100);
}

// --- MAIN LOOP ---
void loop() {
  bool touchState = digitalRead(TOUCH_PIN);

  if (touchState && !lastTouch) {
    currentMode = (currentMode + 1) % 7; 
    animFrame = 0;
    zzzY = 0;
    delay(150); // Debounce
  }
  lastTouch = touchState;

  if (millis() - lastWeatherUpdate > weatherInterval) {
    fetchWeather();
    lastWeatherUpdate = millis();
  }

  switch (currentMode) {
    case 0: drawGreetingPage(); delay(50); break;
    case 1: drawClockPage(); delay(50); break;
    case 2: animSmiling(); break;         
    case 3: drawWeatherPage(); delay(50); break;
    case 4: drawSystemPage(); delay(50); break;
    case 5: drawNetworkPage(); delay(50); break;
    case 6: animSleeping(); break;        
  }
}
