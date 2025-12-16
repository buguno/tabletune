# TableTune 🏔️⚒️

**TableTune** is an IoT monitoring system designed to optimize the performance of **Shaking Tables** (Gravity Concentrating Tables) used in mineral processing. By analyzing vibration patterns and acceleration forces in real-time, it allows operators to fine-tune the table's stroke and frequency for maximum separation efficiency.

## 🎯 Objective

Shaking tables rely on a precise differential motion ("kick") to separate heavy minerals (like gold, tin, or tungsten) from lighter waste rock. **TableTune** uses an **MPU6050** accelerometer coupled with an **ESP8266** to capture this motion profile, helping to visualize the "kick" intensity and stability.

## 🛠️ Hardware

- **Micro-controller:** ESP8266 (NodeMCU / Wemos D1 Mini)
- **Sensor:** MPU6050 (6-axis Accelerometer/Gyroscope)
- **Connection:** I2C Protocol
  - **SDA:** Pin D2
  - **SCL:** Pin D1

## ⚙️ Configuration Logic

The firmware is specifically tuned for the high-impact environment of a mineral shaking table:

- **Accelerometer Range:** `±8G` (Configured to capture high-intensity mechanical kicks without saturation).
- **Bandwidth Filter:** `44Hz` (Filters out high-frequency electrical noise while preserving the mechanical vibration profile).
- **Sampling:** High-speed serial output for real-time plotting.

## 🚀 How to Run

1. Install the required libraries in Arduino IDE:
   - `Adafruit MPU6050`
   - `Adafruit Unified Sensor`
   - `Adafruit BusIO`
2. Connect the ESP8266 via USB.
3. Select your board (e.g., "NodeMCU 1.0").
4. Upload the `tabletune.ino` firmware.
5. Open **Serial Plotter** (Tools > Serial Plotter) at **115200 baud** to visualize the table's heartbeat.

## 🤝 Credits & Partnerships

This project was developed for **CT Mineral** in partnership with:

- **EmbarcaTech**
- **LAICA** at **IFRN - Currais Novos Campus**

## 📝 License

This project is open-source. Feel free to modify and adapt it for your mining operations.
