# Architecture Overview

ESP32 RTK base + rover stakeout system (see [[Solution Overview]] for full detail).

## Block diagram

```mermaid
flowchart TB
    subgraph BASE["Base Station"]
        BA[Dual-band GNSS + ground plane]
        BF9[ZED-F9P]
        BE[ESP32-WROOM]
        BR[E22-900 Radio]
        BA --> BF9
        BF9 -->|RTCM UART2| BE --> BR
    end

    BR -.->|915 MHz RTCM| RR

    subgraph ROVER["Rover"]
        RR[E22-900 Radio]
        RE[ESP32-S3]
        RF9[ZED-F9P]
        RA[GNSS on stick]
        UI[TFT + Buttons]
        RR --> RE -->|RTCM| RF9
        RA --> RF9
        RF9 -->|NMEA| RE --> UI
    end
```

## Subsystems

| Subsystem | Responsibility | Primary docs |
|-----------|----------------|--------------|
| Hardware | F9P, ESP32, E22, antennas, power | [[Base Station Design]], [[Rover Design]], [[BOM]] |
| Firmware | RTCM bridge, UI, waypoints | [[Firmware Architecture]] |
| Radio | RTCM transport ≤ 800 m | [[Radio Link]] |
| Enclosure | Pole base, handheld + stick | [[Enclosure Overview]] |

## External interfaces

[[System Interfaces]] — UART pin map, JSON waypoints, field log CSV.

## Verification

[[System Integration Checklist]] — required after every change.

---

#status/review
