# Prototype wiring quick reference

Matches firmware headers and [[System Interfaces]].

## Base (ESP32-WROOM + simpleRTK2B + E22 + 12 V battery)

| From | To | Notes |
|------|-----|-------|
| F9P UART2 TX | ESP32 GPIO16 | RTCM stream |
| 12 V battery | Buck 5 V | Through fuse + LVC, then F9P + ESP32 |
| ESP32 GPIO18/19 | E22 RXD/TXD | Radio |
| ESP32 GPIO4/5 | E22 M0/M1 | Both LOW = transparent |

## Rover (ESP32-S3 + 7" board)

| From | To | Notes |
|------|-----|-------|
| F9P UART1 TX | GPIO18 | NMEA |
| GPIO17 | F9P UART1 RX | Config |
| GPIO9 | F9P UART2 RX | RTCM in |
| E22 ↔ GPIO43/44 | Radio | 915 MHz US |
| GPIO38/39 | MARK / MENU buttons | Touch on LCD for list nav |

Full map: [[Rover Design]]

## Bench test without GNSS

1. Flash both firmware builds.
2. Looped UART test: base F9P disconnected, inject bytes on GPIO16 — verify on rover F9P UART2 (logic analyzer).
3. With radios: verify byte counters match on serial logs.

Full checklist: [[System Integration Checklist]]
