---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-003: ESP32-WROOM base, ESP32-S3 rover

## Context

Base only bridges UART streams; rover needs TFT UI and waypoint list in RAM.

## Decision

| Unit | MCU |
|------|-----|
| Base | **ESP32-WROOM-32** (dual-core, 520 KB SRAM) |
| Rover | **ESP32-S3-WROOM-1** with **8 MB PSRAM** |

## Reasoning

- Base task load < 5% CPU: read RTCM from F9P UART2, write to E22 serial — classic ESP32 is sufficient and ~$5 cheaper.
- Rover: 320×240 RGB565 framebuffer ≈ 150 KB; waypoint list, strings, and RTK parsing benefit from PSRAM.
- S3 has better GPIO matrix for parallel SPI display + multiple buttons.

## Alternatives

| Option | Why not |
|--------|---------|
| Same ESP32-S3 both | Unnecessary cost on base |
| ESP32-C3 | Fewer UARTs, weaker UI support |
| External co-processor for UI | BOM and firmware complexity |

## Links

- [[Base Station Design]], [[Rover Design]]
- [[Firmware Architecture]]
