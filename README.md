# 🧺 ESP32 Smart Washing Machine Controller

An ESP32-based washing machine controller with a rotary encoder, a 128×64 OLED display, relay outputs, automatic water filling, automatic temperature control and heater on/off control.

//image

> ⚠️ **Safety warning:** This project switches **mains voltage (110/230V AC)** together with **water**. Wrong wiring can cause electric shock, fire or death. Use proper insulation, a fuse, an RCD/GFCI, and a grounded enclosure. Build and use it at your own risk. See [docs/SAFETY.md](docs/SAFETY.md).

---

## ✨ Features

- 🎛️ Rotary encoder menu: rotate to select, press to confirm, long-press to stop
- 🖥️ 128×64 OLED display showing mode, stage, temperature, water level and time left
- 💧 Automatic water filling (inlet valve relay)
- 🌡️ Automatic temperature control with heater on/off and hysteresis
- 🔄 5 wash programs: **Easy, Normal, Hard, Last Drain, Dry**
- ⏸️ Pause / resume / emergency stop
- 🔒 Safety timeouts (fill timeout, heater max time, over-temperature cut-off)

---

## 🧩 Hardware

| Part | Qty | Notes |
|------|-----|-------|
| ESP32 DevKit (30/38 pin) | 1 | Main controller |
| SSD1306 OLED 128×64 (I2C) | 1 | Display |
| Rotary encoder (KY-040 or similar) with button | 1 | User input |
| Relay module (opto-isolated, 4 channel) | 1 | Inlet valve, heater, drain pump, motor |
| Temperature sensor (DS18B20 waterproof) | 1 | Water temperature |
| Water level sensor / pressure switch | 1 | Optional, recommended |
| 5V power supply | 1 | For ESP32 and relay board |

> Adjust this table to match your actual parts.

### Default pin mapping

| Function | ESP32 GPIO |
|----------|-----------|
| OLED SDA | 21 |
| OLED SCL | 22 |
| Encoder CLK (A) | 18 |
| Encoder DT (B) | 19 |
| Encoder SW (button) | 23 |
| Relay 1 – Water inlet valve | 25 |
| Relay 2 – Heater | 26 |
| Relay 3 – Drain pump | 27 |
| Relay 4 – Motor (wash/spin) | 14 |
| DS18B20 data | 4 |
| Water level sensor | 34 |

> Change these to match your code (`config.h`). Full wiring: [docs/WIRING.md](docs/WIRING.md).

---

## 🔄 Wash Modes

| Mode | Description | Water Temp | Typical Use |
|------|-------------|-----------|-------------|
| 🟢 Easy | Short, gentle wash | Cold / ~30°C | Light clothes, delicates |
| 🔵 Normal | Standard wash cycle | ~40°C | Everyday clothes |
| 🔴 Hard | Long, heated wash | ~60°C | Heavily soiled clothes |
| 🚰 Last Drain | Drains all water out | – | End of wash / emergency drain |
| 🌀 Dry | Spin / dry cycle | – | Remove water from clothes |

Detailed stage timings: [docs/MODES.md](docs/MODES.md).

---

## 🖥️ Usage

1. Power on the controller.
2. Rotate the encoder to choose a mode.
3. Press the encoder to start.
4. Watch the stage and temperature on the OLED.
5. **Long-press** the button to pause or stop at any time.

Example screen:

```
 NORMAL MODE
 Stage: WASH
 Temp : 38.5C -> 40C
 Water: FULL
 Time : 12:30
```

---

## 🛠️ Installation

### Arduino IDE
1. Install the ESP32 board package (Espressif Systems) in Boards Manager.
2. Install libraries via Library Manager:
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
   - `OneWire`
   - `DallasTemperature`
   - `ESP32Encoder` (or the encoder library you used)
3. Open the `.ino` file from this repo.
4. Select board **ESP32 Dev Module** and the correct COM port.
5. Click **Upload**.

### PlatformIO
```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
monitor_speed = 115200
lib_deps =
    adafruit/Adafruit SSD1306
    adafruit/Adafruit GFX Library
    paulstoffregen/OneWire
    milesburton/DallasTemperature
```

---

## 📁 Project Structure

```
.
├── src/ or *.ino        # Main firmware
├── docs/
│   ├── WIRING.md        # Wiring & circuit notes
│   ├── MODES.md         # Wash program details
│   ├── SAFETY.md        # Safety guidelines
│   └── TROUBLESHOOTING.md
├── images/              # Photos, schematic, screenshots
├── LICENSE
└── README.md
```

---

## 🧪 Testing Checklist

- [ ] Display shows menu correctly
- [ ] Encoder rotation and press detected
- [ ] Each relay switches the correct device (test **without** mains first)
- [ ] Temperature reading is accurate
- [ ] Heater turns off at target temperature
- [ ] Fill stops when water level is reached
- [ ] Emergency stop works

---

## 🗺️ Roadmap

- [ ] Wi-Fi status / web dashboard
- [ ] Door lock sensor
- [ ] Custom user programs saved in flash (NVS)
- [ ] Buzzer when cycle finishes
- [ ] OTA firmware updates

---

## 🤝 Contributing

Contributions are welcome! Fork the repo, create a branch, commit and open a Pull Request. Please describe hardware changes clearly.

## 📜 License



## 👤 Author

**Hassan Mahmud** – [@your-github](https://github.com/HasanMahmud98)

If this project helped you, please ⭐ the repo!
