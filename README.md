```markdown
# 🚀 ESP32-S3 Smart Interactive Desk Assistant

An interactive IoT desktop gadget built with an **ESP32-S3**, **0.96" SSD1306 OLED Display**, and a **Capacitive Touch Sensor**. It fetches real-time network and weather data over Wi-Fi and lets you cycle through 7 interactive screens using touch controls.

---

## 🌟 Key Features

- **Dynamic Time-Based Greeting:** Welcomes you with "Good Morning", "Good Afternoon", or "Good Evening" based on real-time clock data.
- **NTP Digital Clock:** Synchronizes precise time and date automatically via internet time servers.
- **Interactive Animations:** Features custom animated faces (smiling, blinking, and sleeping "Zzz" animations).
- **Live Weather Station:** Fetches live local temperature, humidity, and atmospheric conditions from the OpenWeatherMap API over Wi-Fi.
- **System Diagnostic Monitor:** Displays real-time ESP32-S3 internal metrics (Free Heap/RAM, CPU frequency, and system uptime).
- **Network Monitor:** Monitors active Wi-Fi connection details including SSID, local IP address, and signal strength (RSSI).
- **Capacitive Touch Navigation:** Easily switch between all 7 screen modes with a touch gesture.

---

## 🛠️ Hardware Requirements & Wiring

### Components List
* **ESP32-S3 Development Board**
* **0.96" SSD1306 OLED Display** (128x64 I2C)
* **TTP223 Capacitive Touch Sensor Module**
* Breadboard & Jumper Wires

### Pin Configuration Table

| Component Pin | ESP32-S3 Pin | Function |
| :--- | :--- | :--- |
| **OLED SDA** | GPIO 8 | I2C Data Line |
| **OLED SCL** | GPIO 9 | I2C Clock Line |
| **OLED VCC** | 3.3V | Power |
| **OLED GND** | GND | Ground |
| **Touch Sensor SIG** | GPIO 4 | Touch Digital Input |
| **Touch Sensor VCC** | 3.3V / 5V | Power |
| **Touch Sensor GND** | GND | Ground |

---

## 💻 Software & Libraries Required

Make sure you have the **ESP32 Board Package** installed in your Arduino IDE, along with the following libraries (installable via **Tools -> Manage Libraries**):

* `Adafruit_SSD1306`
* `Adafruit_GFX`
* `ArduinoJson` (v6 or higher)
* `WiFi` & `HTTPClient` (Built into ESP32 Core)

---

## ⚙️ Setup & Installation Instructions

1. **Clone the Repository:**
   ```bash
   git clone [https://github.com/YOUR_USERNAME/ESP32S3-Desk-Assistant.git](https://github.com/YOUR_USERNAME/ESP32S3-Desk-Assistant.git)

```

2. **Open Code:** Open `ESP32S3-Desk-Assistant.ino` in your Arduino IDE.
3. **Configure Credentials:** Update the Wi-Fi and API placeholders in the code:
```cpp
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
String apiKey = "YOUR_OPENWEATHERMAP_API_KEY";
String city = "YourCity";
String countryCode = "YourCountryCode";

```


4. **Select Board:** Go to **Tools -> Board -> ESP32S3 Dev Module**.
5. **Upload:** Select your COM port and upload the sketch!

---

## 📜 License

This project is open-source under the [MIT License](https://www.google.com/search?q=LICENSE). Feel free to modify and build upon it!

```

```
