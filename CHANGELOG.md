# Changelog

All notable changes to ESP32 IR Universal are documented here.
The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/)
and this project uses [Semantic Versioning](https://semver.org/).

## 1.0.1 - 2026-12-06

### Fixed

- CI compile workflow: correct sketch path, pin IRremote 4.3.1 and ESP32 core
  2.0.17 (newer releases changed the IR timer API and broke the build).

## 1.0.0 - 2026-12-06

First public release.

### Added

- Learn IR codes from any remote (protocol, address, command, bits, raw timings).
- Replay the last learned code as raw timings (`/api/ir/send`).
- Send NEC codes directly (`/api/ir/nec?addr=..&cmd=..`) for simple on/off buttons.
- Built-in web page with live code display and replay buttons.
- IOT Hub integration through plain HTTP URLs in `hub.json`.
- GitHub Actions workflow that compiles the sketch for `esp32:esp32:esp32`.
