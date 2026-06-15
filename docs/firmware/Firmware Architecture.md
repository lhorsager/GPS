# Firmware Architecture

PlatformIO monorepo with shared libraries and two build environments.

## Repository layout

```
firmware/
├── platformio.ini          # env:base, env:rover
├── README.md
├── common/
│   ├── include/
│   │   ├── pins_base.h
│   │   ├── pins_rover.h
│   │   ├── rtk_config.h
│   │   └── waypoint.h
│   └── src/
│       ├── radio_bridge.cpp    # UART ↔ UART pipe
│       ├── nmea_parser.cpp     # GGA fix quality
│       └── waypoint_store.cpp  # JSON + CSV log
├── base/
│   └── src/main.cpp
└── rover/
    └── src/main.cpp
```

## Build environments

| Env | Board | Purpose |
|-----|-------|---------|
| `base` | `esp32dev` | RTCM bridge, status LED |
| `rover` | `esp32-s3-devkitc-1` | UI, waypoints, bridge |

```bash
cd firmware
pio run -e base
pio run -e rover
pio run -e base -t upload
```

## Base application flow

```mermaid
stateDiagram-v2
    [*] --> Boot
    Boot --> WaitSurvey: F9P survey-in
    WaitSurvey --> Streaming: 3D fix + survey complete
    Streaming --> Streaming: Copy UART2 → Radio UART
```

Tasks:
1. Optional: send UBX to confirm RTCM messages enabled
2. `RadioBridge`: hardware UART2 (F9P) → UART1 (E22), zero copy ring buffer
3. LED: blink rate = survey vs fixed base

## Rover application flow

```mermaid
stateDiagram-v2
    [*] --> Boot
    Boot --> InitDisplay
    InitDisplay --> Navigate: Load waypoints
    Navigate --> Navigate: Update distance/bearing + fix banner
    Navigate --> MarkDone: MARK + RTK fixed
    MarkDone --> Navigate: Next point
```

**Display:** Waveshare **7" 800×480** — LVGL UI planned; serial debug until BSP integrated.

**Trees:** UI shows FLOAT warning; mark blocked until FIXED ([[Field Environment]]).

Tasks:

1. `RadioBridge`: E22 UART → F9P UART2 RX
2. `NmeaParser`: read GGA from F9P UART1 → fix quality, lat/lon
3. `WaypointStore`: load/save JSON, append CSV on mark
4. Display BSP + LVGL (7" touch) when hardware arrives

## RTK configuration

F9P profiles applied via u-center initially; optional UBX boot scripts in `rtk_config.h` constants.

Base RTCM set documented in [[RTK Stack]] and [[Radio Link]].

## Dependencies (PlatformIO)

- `base`: Arduino framework only (minimal)
- `rover`: + `ArduinoJson`, future `TFT_eSPI`

## Testing

| Test | Command / method |
|------|------------------|
| Base bridge loopback | Short E22 TX→RX, count bytes |
| Rover parser | Inject NMEA sample in unit test |
| End-to-end | [[System Integration Checklist]] |

---

#status/review

## Links

- [[Base Station Design]]
- [[Rover Design]]
- [[Firmware Test Plan]]
