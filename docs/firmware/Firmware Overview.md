# Firmware Overview

ESP32 firmware for base and rover — see [[Firmware Architecture]] for layout and build instructions.

## Environments

| Target | Path | Role |
|--------|------|------|
| Base | `firmware/` env `base` | RTCM UART bridge to E22 |
| Rover | `firmware/` env `rover` | Radio → F9P, NMEA, waypoints, buttons |

## RTK on module

ESP32 does **not** run RTK math — see [[RTK Stack]] for ZED-F9P configuration.

## Test

[[Firmware Test Plan]] and [[System Integration Checklist]]

---

#status/review
