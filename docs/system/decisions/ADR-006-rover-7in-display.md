---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-006: 7-inch 800×480 display on integrated ESP32-S3 LCD board

## Context

User requires a **7" TFT** for readable outdoor waypoint navigation. A 2.8" SPI display is too small for list + map-style UI at arm's length.

## Decision

Use **Waveshare ESP32-S3-Touch-LCD-7** (or equivalent **800×480 RGB + capacitive touch**, 16 MB flash / 8 MB PSRAM) as the rover compute and display unit.

- **Resolution:** 800 × 480
- **Interface:** RGB parallel (on-board — not SPI)
- **UI stack (planned):** LVGL or LovyanGFX
- **Input:** Capacitive touch **plus** 2–3 physical buttons (MARK DONE, BACK) for gloved use

## Options considered

| Option | Pros | Cons | Verdict |
|--------|------|------|---------|
| **Integrated S3 + 7" RGB board** | PSRAM, proven drivers, one SKU | ~$60 vs $12 small TFT | **Selected** |
| 7" SPI display | Simple wiring | Unusable refresh rate at 800×480 | Rejected |
| Separate S3 + HDMI/DSI | Flexible | No standard DSI on ESP32 | Rejected |
| Tablet + Bluetooth | Large screen | Violates standalone rugged handheld | Rejected |

## Consequences

- Rover BOM and enclosure grow (~170 × 120 mm face).
- **2× 18650 parallel** (6000 mAh) recommended for ≥ 6 h with backlight at 50%.
- F9P and E22 wire to **expansion header** — pin map in [[Rover Design]]; verify against Waveshare GPIO chart before soldering.
- Firmware: add display libslibs when board arrives; serial-only UI works until then.

## Links

- [[Rover Design]]
- [[BOM]]
