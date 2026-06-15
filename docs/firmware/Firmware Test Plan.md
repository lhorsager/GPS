# Firmware Test Plan

Unit, integration, and field tests for embedded software.

## Test levels

| Level | Focus |
|-------|-------|
| Unit | Parsing, state machines, config serialization |
| Integration | GNSS module, NTRIP, flash wear |
| HIL | Simulated corrections, replay logs |
| Field | Open sky, baseline rover/base pairs |

## Test cases

| ID | Description | Method | Pass criteria |
|----|-------------|--------|---------------|
| FW-T-001 | Boot to safe default config | Power cycle | Valid NMEA, no crash |
| FW-T-002 | NTRIP reconnect after drop | Network fault inject | Reconnect ≤ ___ s |
| FW-T-003 | RTK fixed in open sky | Rover + base or CORS | Fixed within ___ min |

Use [[Test Case]] template for new entries.

## Test assets

- Recorded RTCM streams for replay
- Known baseline survey points for accuracy check

---

#status/draft
