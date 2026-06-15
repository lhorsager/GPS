# System Interfaces

Physical, electrical, and protocol interfaces — v1 ESP32 RTK system.

## Physical interfaces

| Interface | Base | Rover |
|-----------|------|-------|
| Power | 12 V DC barrel, 2 A max | USB-C charge; internal 18650 |
| GNSS antenna | SMA female, pole top | SMA via cable to stick top |
| Radio antenna | SMA/U.FL to 915 MHz whip | Same |
| Service | USB on F9P board (config) | USB on ESP32-S3 (waypoint upload) |

## UART map (must match firmware)

### Base (ESP32-WROOM)

| UART | Baud | Direction | Peer |
|------|------|-----------|------|
| UART0 (GPIO1/3) | 115200 | ESP ↔ F9P | F9P UART1 (NMEA/UBX config) |
| UART2 (GPIO16/17) | 115200 | F9P → ESP | F9P UART2 TX (RTCM) |
| UART1 (GPIO18/19) | 115200 | ESP ↔ E22 | Radio transparent |

### Rover (ESP32-S3)

| UART | Baud | Direction | Peer |
|------|------|-----------|------|
| UART1 (GPIO17/18) | 115200 | ESP ↔ F9P | F9P UART1 (NMEA in) |
| UART2 (GPIO8/9) | 115200 | ESP → F9P | F9P UART2 RX (RTCM in) |
| UART0 (GPIO43/44) | 115200 | ESP ↔ E22 | Radio transparent |

Source of truth: `firmware/common/include/pins_base.h`, `pins_rover.h`.

## Radio RF

| Parameter | Value |
|-----------|-------|
| Frequency | 915 MHz (US) — E22-900T22D |
| Pairing | Same channel, network ID, air rate |
| Payload | Raw RTCM 3.x bytes |

See [[Radio Link]].

## Data protocols

| Protocol | Base | Rover |
|----------|------|-------|
| RTCM 3.x MSM4 | Out UART2 → radio | Radio → UART2 in |
| NMEA GGA/GST | Optional monitor | In for fix quality UI |
| UBX NAV-PVT | Optional | Preferred for fix type enum |

## Waypoint upload (USB serial)

JSON schema on rover:

```json
{
  "job_id": "field-001",
  "points": [
    {"id": 1, "name": "CP-A", "lat": 44.123456, "lon": -93.654321, "alt": 280.5},
    {"id": 2, "name": "CP-B", "lat": 44.123500, "lon": -93.654100, "alt": 280.2}
  ]
}
```

Command: `$WP,LOAD,<json>` or file drop via serial menu.

## Field log CSV (rover out)

```
timestamp,point_id,name,lat,lon,alt,h_acc_mm,fix_type
```

---

#status/review
