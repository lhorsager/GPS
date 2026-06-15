# Firmware

PlatformIO project for **base** and **rover** units.

## Prerequisites

- [PlatformIO](https://platformio.org/) (VS Code extension or CLI)

## Build & upload

```bash
cd firmware
pio run -e base
pio run -e rover
pio run -e base -t upload --upload-port COMx
pio run -e rover -t upload --upload-port COMy
```

## Architecture

| Environment | MCU | Role |
|-------------|-----|------|
| `base` | ESP32-WROOM | F9P UART2 (RTCM) → E22 radio |
| `rover` | ESP32-S3 | E22 → F9P UART2; NMEA parse; waypoints |

Shared code in `common/`. Pin maps: `common/include/pins_base.h`, `pins_rover.h`.

Documentation: [Firmware Architecture](../docs/firmware/Firmware%20Architecture.md)

## Serial commands (rover)

- `$WP,LIST` — list loaded waypoints
- `$WP,LOAD,{json}` — load waypoint job (see System Interfaces)

## Integration test

Before field use, complete [System Integration Checklist](../docs/system/System%20Integration%20Checklist.md).
