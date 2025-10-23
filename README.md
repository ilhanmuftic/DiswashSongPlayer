# 🧼 ESP32 Dishwashing Music Trigger

This project uses an **ESP32** and an **ultrasonic distance sensor (HC-SR04)** to automatically play music while you’re washing dishes.

---

## 🧠 How It Works

1. ESP32 connects to your **Wi-Fi network**.
2. Continuously measures distance with the ultrasonic sensor.
3. If movement is detected **within 80 cm for 10 seconds**, it sends an **MQTT message**.
4. A **Python listener** on your laptop receives that message and starts music (YouTube or local file).

---

## ⚙️ Hardware Setup

| Component | ESP32 Pin |
| --------- | --------- |
| TRIG      | GPIO 5    |
| ECHO      | GPIO 18   |
| VCC       | 5 V       |
| GND       | GND       |

---

## 💻 Software Setup

### ESP32

1. Flash the provided Arduino sketch.
2. Update your Wi-Fi credentials:

   ```cpp
   const char* ssid = "<WIFI>";
   const char* password = "<PASSWORD>";
   ```
3. Set your MQTT broker IP (your laptop’s local IP).

### Laptop

1. Install an MQTT broker (e.g., Mosquitto).
2. Install Python dependencies:

   ```bash
   pip install paho-mqtt
   ```
3. Run the listener:

   ```bash
   python mqtt_listener.py
   ```

---

## 🎵 Result

When you stand near the sink for about **10 seconds**, the ESP32 detects your presence and automatically triggers your laptop to play music.

