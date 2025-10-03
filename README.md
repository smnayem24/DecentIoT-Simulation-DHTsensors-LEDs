## DecentIoT LED + DHT22 (Wokwi Simulation)

ESP32 project that controls two LEDs via DecentIoT virtual pins and publishes DHT22 temperature/humidity to the DecentIoT cloud dashboard. Includes Wokwi simulation setup and execution flow.

### What this project uses

- **Board**: ESP32 DevKit (`esp32dev`)
- **Sensors/Actuators**: DHT22, two single-color LEDs
- **Cloud/Dashboard**: `https://www.decentiot.cloud` (DecentIoT dashboard)
- **Library**: DecentIoT MQTT Library [`https://github.com/DecentIoT/DecentIoT_mqtt_Lib.git`]
- **Simulation**: Wokwi (VS Code extension or web) [Recommend to use VS code or Cursor wokwi extension]

### Virtual pins mapping

- `P0` → LED1 (GPIO 13)
- `P1` → LED2 (GPIO 12)
- `P2` → Temperature (DHT22)
- `P3` → Humidity (DHT22)
- `P5` → Device heartbeat/message every 30s

### File overview

- `src/main.cpp`
  - Uses `WiFi.h` (ESP32), connects to MQTT (TLS 8883), and DecentIoT.
  - `DECENTIOT_RECEIVE(P0)` and `DECENTIOT_RECEIVE(P1)` control the LEDs.
  - `DECENTIOT_SEND(P2, 5*1000)` and `DECENTIOT_SEND(P3, 5*1000)` publish DHT22 temperature and humidity every 5s.
  - `DECENTIOT_SEND(P5, 30*1000)` sends a periodic message.
- `platformio.ini`
  - `env:esp32dev` with dependencies (`ArduinoJson`, `DecentIoT_mqtt_Lib`, `DHT sensor library`).
- `diagram.json`
  - Wokwi wiring: ESP32 board, DHT to GPIO 4, LEDs to GPIO 13/12.
- `wokwi.toml`
  - Points Wokwi to `.pio/build/esp32dev/firmware.bin` and `.elf`.

### Hardware pinout (Wokwi diagram)

- DHT22: `VCC → 3V3`, `GND → GND`, `DATA → GPIO 4`
- LED1 anode → GPIO 13, cathode → GND
- LED2 anode → GPIO 12, cathode → GND

## Requirements

- VS Code with PlatformIO and Wokwi extensions
- Valid DecentIoT credentials for `PROJECT_ID`, `USER_ID`, `DEVICE_ID` and MQTT broker credentials. You will get them all from DecentIoT WebApp once you configure our Decent Project.
- Internet connection for MQTT over TLS (port 8883)

## Configure

1) Edit `src/main.cpp` and set:
   - `MQTT_BROKER`, `MQTT_PORT` (8883), `MQTT_USERNAME`, `MQTT_PASSWORD`
   - `PROJECT_ID`, `USER_ID`, `DEVICE_ID`
   - `WIFI_SSID` = `"Wokwi-GUEST"`, `WIFI_PASS` = `""` for Wokwi

2) Ensure `platformio.ini`:

```ini
[env:esp32dev]
platform = espressif32
board = esp32dev
framework = arduino
lib_deps =
  bblanchon/ArduinoJson @ ^6.21.5
  https://github.com/DecentIoT/DecentIoT_mqtt_Lib.git
  adafruit/DHT sensor library@^1.4.6
```

3) Ensure `wokwi.toml` paths point to ESP32 build outputs:

```toml
[wokwi]
version = 1
firmware = ".pio/build/esp32dev/firmware.bin"
elf = ".pio/build/esp32dev/firmware.elf"
```

4) In `diagram.json`, use ESP32 board and pins (GPIO numbers), e.g. `wokwi-esp32-devkit-v1`, DHT on `esp:4`, LEDs on `esp:13` and `esp:12`.

## Run (Wokwi simulation)

1) Build once in PlatformIO: Project Tasks → `esp32dev` → Build
2) Open Wokwi and run the simulation (it will load the built firmware from `.pio/build/esp32dev`)
3) Open Serial Monitor at 115200 to view logs:
   - WiFi connection → MQTT connection → DecentIoT begin
   - `[P0]/[P1]` logs when toggling LEDs from dashboard
   - `[P2]/[P3]` periodic temp/humidity values
   - `[P5]` periodic heartbeat message

### Quick start (CLI)

Run these once to build artifacts that Wokwi will load:

```bash
# Build using the esp32dev environment
pio run -e esp32dev

# (Optional) Open serial monitor at 115200
pio device monitor -b 115200

# (Hardware only) Upload to a connected ESP32 board
pio run -e esp32dev -t upload
```

## Dashboard (www.decentiot.cloud)

- Create a project and device, note `PROJECT_ID`, `USER_ID`, `DEVICE_ID`.
- Add widgets to the Dashboard:
  - Switch widgets bound to `P0` and `P1` for LED control
  - Gauges/Charts bound to `P2` (temperature) and `P3` (humidity)
  - Text/Status widget for `P5`

## Troubleshooting

- No build produced: run a PlatformIO build before starting Wokwi so `.pio/build/esp32dev` exists.
- WiFi fails in Wokwi: use `Wokwi-GUEST` with empty password.
- MQTT/TLS issues: verify broker host/port 8883 and credentials; confirm firewall allows outbound.
- No P2/P3 data: ensure DHT wiring to GPIO 4, and watch Serial for NaN reads; the project publishes every 5s via `DECENTIOT_SEND` handlers.

## License

Apache-2.0 (see DecentIoT library license for library specifics).


