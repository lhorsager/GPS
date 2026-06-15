---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-005: On-device waypoint list with field check-off

## Context

User loads points, walks to each, presses button to mark complete. No laptop required in field.

## Decision

- Waypoints stored in rover **SPIFFS/LittleFS** as JSON (`/waypoints.json`).
- Load via **USB serial command**, **WiFi AP upload** (setup only), or SD card (optional v2).
- UI shows: active point name/id, distance/bearing, fix status, list with checkmarks.
- **Buttons:** `UP`, `DOWN`, `SELECT`, `MARK DONE`, `BACK/MENU`.

## Reasoning

| Approach | Pros | Cons |
|----------|------|------|
| **Local list on rover** | Works with no WiFi in field | Must upload job before walk |
| Phone app only | Rich UI | Violates standalone handheld goal |
| Base downloads points over radio | Single source | Radio bandwidth precious; extra protocol |

Mark-done writes timestamp + RTK position to `/field_log.csv` for audit.

## Links

- [[Rover Design]]
- [[Firmware Architecture]]
- [[Requirements]] FR-006–FR-009
