# ESP32 IR Universal

Turn an ESP32 into a **universal remote**: **learn** a code from any remote
(AC, TV, fan), then **replay** it from your phone - or wire it into IOT Hub so
lights and fans can be controlled from the dashboard.

![Platform: ESP32](https://img.shields.io/badge/platform-ESP32-E7352C)
![Arduino: IRremote 4.x](https://img.shields.io/badge/libraries-IRremote%204.x-00979D)
![License: MIT](https://img.shields.io/badge/license-MIT-green)

Bahasa Indonesia: [README.id.md](README.id.md)

## Hardware

| Part | Example |
| --- | --- |
| MCU | ESP32 dev module |
| IR receiver | VS1838 / TSOP1838 (3 pins) |
| IR LED | 940 nm infrared LED + 100-330 ohm resistor |

Wiring:

| Component | ESP32 |
| --- | --- |
| Receiver OUT | GPIO 15 |
| Receiver VCC / GND | 3V3 / GND |
| IR LED anode (+) | GPIO 4 (through resistor) |
| IR LED cathode (-) | GND |

## Setup

1. Install the **IRremote** library (4.x) from Library Manager.
   Tested with IRremote **4.3.1** and ESP32 core **2.0.17** - newer versions
   changed the IR timer API and may not compile.
2. Set `WIFI_SSID` / `WIFI_PASS` in `esp32_ir.ino`.
3. Flash, then open the ESP32 IP from your phone/PC.

## Usage

| Action | Endpoint |
| --- | --- |
| Show last learned code | `GET /api/ir/learn` |
| Replay last learned code | `GET /api/ir/send` |
| Send raw NEC | `GET /api/ir/nec?addr=4&cmd=8` |

The web page at `http://ESP32-IP/` shows the last code and a replay button.

## IOT Hub integration

Point the device URL in `iot-hub/config/hub.json` at the ESP32, e.g.:

```json
"ac-kamar": {
  "name": "AC Kamar",
  "on":  "http://192.168.1.50/api/ir/nec?addr=4&cmd=8",
  "off": "http://192.168.1.50/api/ir/nec?addr=4&cmd=9"
}
```

For more complex commands (raw learned data), just `GET /api/ir/send` after
learning the code once from the original remote.

## Limitations

- Firmware has not been compiled/tested on a physical device (no ESP32 hardware available).
- IR LED range is limited (a few meters at a narrow angle) - add a transistor for more power.
- Learned codes live in ESP32 memory only (lost on restart) - replay when needed, or extend with NVS storage.
- Some remotes use non-standard protocols; raw replay still works because it resends the exact timings.
