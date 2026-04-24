# Hunter Pro-C WiFi — ESP32 Edition

Control your Hunter irrigation system over WiFi from Home Assistant or any HTTP client.

This is a fork of [ecodina/hunter-wifi](https://github.com/ecodina/hunter-wifi) by [Eloi Codina Torras](https://github.com/ecodina), adapted for the **ESP32 DevKit v1** with two key fixes:

- **FreeRTOS interrupt protection** — the original bit-banging code could be preempted by the ESP32 scheduler, corrupting the Hunter SmartPort protocol timing. `noInterrupts()` is now wrapped around the microsecond-level signal so every frame transmits cleanly.
- **Constructor pin order** — `pinMode(OUTPUT)` is called before `digitalWrite(HIGH)` to guarantee the pin is driven HIGH on ESP32 (the reversed order silently fails on ESP32 though it works on ESP8266).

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
| 2× jumper wires (male-to-female) | Male end into Hunter screw terminals |

No resistors, level shifters, or additional components needed.

---

## Wiring

> ⚠️ **Galvanic isolation is required.** Power the ESP32 via a USB phone charger — do **not** power it from the same transformer as the Hunter controller. A standard USB charger provides the necessary isolation automatically.

| ESP32 pin | Hunter terminal | Notes |
|-----------|----------------|-------|
| **D4** (GPIO4) | **REM** | SmartPort data wire |
| **3.3V** | **AC#2** | Voltage reference — use 3.3V, **not GND** |

The Hunter's REM port is referenced to AC#2. Connecting the ESP32's 3.3V to AC#2 aligns the voltage reference so the 3.3V GPIO signal is correctly interpreted by the Hunter.

**Do not connect ESP32 GND to any Hunter terminal.**

![Wiring diagram](docs/images/connection.png)

---

## Installation

### 1. Install PlatformIO

- [VS Code](https://code.visualstudio.com/) with the [PlatformIO extension](https://platformio.org/install/ide?install=vscode), or the [PlatformIO CLI](https://docs.platformio.org/en/latest/core/installation/index.html)

### 2. Configure (optional)

Edit `esp8266-hunter-sprinkler/include/global_config.h` to customise:

```c
#define REM_PIN    4              // GPIO4 = D4 on ESP32 DevKit
#define SSID_AP    "WateringSystemAP"  // Hotspot name for first-time WiFi setup
#define PWD_AP     ""             // Leave empty for open AP, or set a password
#define HOSTNAME   "X-CORE"       // Accessible at http://x-core.local
```

### 3. Flash firmware and web UI

```bash
cd esp8266-hunter-sprinkler
pio run --target upload          # flash firmware
pio run --target uploadfs        # upload web UI files
```

In VS Code: click **→ Upload**, then **Upload Filesystem Image** from the PlatformIO toolbar.

### 4. First-time WiFi setup

1. Power the ESP32 via USB
2. On your phone or laptop, connect to the **"WateringSystemAP"** WiFi network
3. A captive portal opens — enter your home WiFi credentials and save
4. The ESP32 reboots and connects. Access it at `http://x-core.local` or find its IP in your router

### 5. Test a zone

```
http://x-core.local/api/start/zone/1?time=1    # run zone 1 for 1 minute
http://x-core.local/api/stop/zone/1            # stop zone 1
```

Full API reference: [`docs/pages/api.md`](docs/pages/api.md)

---

## Home Assistant integration

Add REST commands to your HA configuration:

```yaml
# configuration.yaml or a package file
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

Then create template switches for each zone and add them to your Lovelace dashboard.

---

## MQTT

The firmware also supports MQTT. See [`docs/pages/mqtt.md`](docs/pages/mqtt.md).

---

## Credits

Built on the work of:

- **[Eloi Codina Torras (ecodina)](https://github.com/ecodina/hunter-wifi)** — original firmware, ESP8266 port, REST API, MQTT, web UI, and documentation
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
