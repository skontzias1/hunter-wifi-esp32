# Hunter Pro-C WiFi — ESP32 Edition

Control your Hunter irrigation system over WiFi from Home Assistant or any HTTP client.

This is a fork of [ecodina/hunter-wifi](https://github.com/ecodina/hunter-wifi) by [Eloi Codina Torras](https://github.com/ecodina), adapted for the **ESP32 DevKit v1** with two key fixes:

- **FreeRTOS interrupt protection** — the original bit-banging code could be preempted by the ESP32 scheduler, corrupting the Hunter SmartPort protocol timing. `noInterrupts()` is now wrapped around the microsecond-level signal so every frame transmits cleanly.
- **Constructor pin order** — `pinMode(OUTPUT)` is called before `digitalWrite(HIGH)` to guarantee the pin is driven HIGH on ESP32 (the reversed order silently fails on ESP32 though it works on ESP8266).

Both a **PlatformIO firmware** (REST API + MQTT + web UI) and an **ESPHome configuration** (native Home Assistant integration) are included.

---

## Compatible controllers

Any Hunter controller with a **REM / SmartPort** terminal:
- Hunter Pro-C ✅ (tested)
- Hunter X-Core (reported working by others)
- Any Hunter product listed as [Roam-compatible](https://www.hunterindustries.com/en-metric/irrigation-product/remotes/roam)

---

## Hardware

| Part | Notes |
|------|-------|
| ESP32 DevKit v1 (ESP-WROOM-32) | ~$5, any 30-pin or 38-pin variant |
| USB phone charger | Powers the ESP32 and provides galvanic isolation from Hunter's AC system |
| 2× jumper wires (male-to-male) | Male end into Hunter screw terminals |

No resistors, level shifters, or additional components needed.

---

## Wiring

> ⚠️ **Galvanic isolation is required.** Power the ESP32 via a USB phone charger — do **not** power it from the same transformer as the Hunter controller. A standard USB charger provides the necessary isolation automatically.

| ESP32 pin | Hunter terminal | Notes |
|-----------|----------------|-------|
| **D4** (GPIO4) | **REM** | SmartPort data wire |
| **3.3V** | **AC#2** | Voltage reference — use 3.3V, **not GND** |

The Hunter's REM port is referenced to AC#2. Connecting the ESP32's 3.3V to AC#2 aligns the voltage reference so the 3.3V GPIO signal is correctly interpreted as logic HIGH by the Hunter.

**Do not connect ESP32 GND to any Hunter terminal.**

---

## Installation — PlatformIO (recommended)

The PlatformIO firmware exposes a REST API and web UI. This is the most reliable approach for ESP32.

### 1. Install tools

- [VS Code](https://code.visualstudio.com/) with the [PlatformIO extension](https://platformio.org/install/ide?install=vscode)
- Or the [PlatformIO CLI](https://docs.platformio.org/en/latest/core/installation/index.html)

### 2. Configure

Optionally edit `esp8266-hunter-sprinkler/include/global_config.h`:

```c
#define REM_PIN    4              // GPIO4 = D4 on ESP32 DevKit
#define SSID_AP    "WateringSystemAP"  // Hotspot name for first-time setup
#define PWD_AP     ""             // Leave empty for open AP, or set a password
#define HOSTNAME   "X-CORE"       // mDNS name: x-core.local
```

### 3. Flash

```bash
cd esp8266-hunter-sprinkler
pio run --target upload
pio run --target uploadfs   # uploads the web UI files
```

Or in VS Code: click the **→ Upload** button, then **Upload Filesystem Image**.

### 4. First-time WiFi setup

1. Power the ESP32 via USB
2. Connect your phone to the **"WateringSystemAP"** WiFi network
3. A captive portal opens — enter your home WiFi credentials
4. The ESP32 reboots and connects. Find its IP in your router, or use `http://x-core.local`

### 5. Test

```
http://x-core.local/api/start/zone/1?time=1    # run zone 1 for 1 minute
http://x-core.local/api/stop/zone/1            # stop zone 1
```

Full API reference: [`docs/pages/api.md`](docs/pages/api.md)

---

## Installation — ESPHome

An ESPHome configuration is included under `esp8266-hunter-sprinkler/esphome/`. This integrates the sprinkler directly into Home Assistant as a native irrigation entity.

### 1. Copy the files

Copy `hunter_roam.h` and `hunter_sprinkler.yaml` into your ESPHome config directory (usually `/config/esphome/` on Home Assistant OS).

### 2. Create secrets

Copy `secrets.yaml.example` to `secrets.yaml` and fill in your values:

```yaml
wifi_ssid: "YourWiFi"
wifi_password: "YourPassword"
hunter_api_key: "generate_with_esphome"
hunter_ota_password: "a_strong_password"
hunter_ap_password: "fallback_ap_password"
```

`secrets.yaml` is excluded from git — never commit it.

### 3. Flash

In the Home Assistant ESPHome add-on:
1. Open **ESPHome → hunter-sprinkler → Install**
2. First flash: choose **"Plug into this computer"** (requires Chrome/Edge)
3. Future updates: choose **"Wirelessly"**

### 4. Adjust zone names and durations

Edit `hunter_sprinkler.yaml` to match your zones. Each valve entry has:

```yaml
- valve_switch: "Front Grass (2)"
  valve_switch_id: zone_2
  run_duration: 600s   # 10 minutes — adjust per zone
```

---

## Home Assistant integration (PlatformIO firmware)

If using the PlatformIO firmware, add REST commands to HA:

```yaml
# packages/sprinkler.yaml
rest_command:
  sprinkler_start_zone:
    url: "http://x-core.local/api/start/zone/{{ zone }}?time={{ duration }}"
    method: GET
    timeout: 30
  sprinkler_stop_zone:
    url: "http://x-core.local/api/stop/zone/{{ zone }}"
    method: GET
    timeout: 30
```

Then create template switches referencing these commands and add them to your Lovelace dashboard. See [`docs/pages/api.md`](docs/pages/api.md) for the full endpoint list.

---

## MQTT

The firmware supports MQTT for home automation integration. See [`docs/pages/mqtt.md`](docs/pages/mqtt.md).

---

## Credits

This project is built on the work of:

- **[Eloi Codina Torras (ecodina)](https://github.com/ecodina/hunter-wifi)** — original hunter-wifi firmware, ESP8266 port, REST API, MQTT, web UI, and documentation
- **[Sebastien (seb821)](https://github.com/seb821/OpenSprinkler-Firmware-Hunter)** — Hunter SmartPort protocol implementation
- **[Scott Shumate](https://www.hackster.io/sshumate/hunter-sprinkler-wifi-remote-control-4ea918)** — original protocol reverse engineering

---

## License

GNU GPL v3 — same as the original project.

    Hunter Roam - WiFi (ESP32 fork)
    Original Copyright (C) 2020-2022  Eloi Codina Torras
    Modifications Copyright (C) 2024  fork contributors

    This program is free software: you can redistribute it and/or modify
    it under the terms of the GNU General Public License as published by
    the Free Software Foundation, either version 3 of the License, or
    (at your option) any later version.
