# Radio Link

915 MHz transparent UART link for RTCM 3.x between base and rover.

## Link budget (0.5 mile / 800 m)

| Parameter | Value |
|-----------|-------|
| Module | EBYTE E22-900T22D (SX1262) |
| TX power | 22 dBm (100 mW) |
| Air data rate | **9.6 kbps** recommended (headroom over ~5 kbps RTCM) |
| UART baud | **115200** (match ESP32 and E22) |
| Expected margin at 800 m LOS | Strong with whip antennas at 2 m height |

Obstructions, trees, and terrain reduce margin — see [[Field Environment]].

| Path type | Planning range |
|-----------|----------------|
| Open LOS | **800 m** (0.5 mi) |
| Scattered trees | **400–500 m** — place base at open edge |
| Dense forest | Not supported — relocate base/rover |

## RTCM bandwidth budget

ArduSimple recommended MSM4 set (1 Hz):

| Message | Typical size | Rate |
|---------|--------------|------|
| 1005 | ~25 B | 1 Hz |
| 1074 | ~200–400 B | 1 Hz |
| 1084 | ~150–300 B | 1 Hz |
| 1094 | ~150–300 B | 1 Hz |
| 1230 | ~20 B | 1 Hz |
| **Total** | **~3–5 kbps** | |

If link drops packets:
1. Reduce 1005 to 0.2 Hz
2. Drop BeiDou MSM4 (1124)
3. Lower base navigation rate (already 1 Hz)

Do **not** drop below GPS+GLONASS MSM4 without testing fix time.

## E22 mode setup

| M1 | M0 | Mode |
|----|-----|------|
| 0 | 0 | Transparent (use this) |

Configure via AT commands once (stored in module EEPROM):

- `AT+ADDRESS=0,1` — base addr 0, rover addr 1 (or broadcast per module manual)
- `AT+CHANNEL=18` — same channel both units (915.0 MHz + channel offset per datasheet)
- `AT+NETWORKID=RTK1` — private network id
- `AT+RATE=9` — air rate code for 9.6 kbps (verify against E22 manual table)

**Both modules must have identical RF settings.**

## Wiring

```
ESP32 UART  <--TX/RX-->  E22 (3.3 V TTL)
E22 ANT  <--->  915 MHz whip (λ/4 ≈ 8 cm)
```

Separate **GNSS** and **915 MHz** antennas by ≥ 30 cm when possible.

## Data path (firmware)

```
Base F9P UART2 TX → ESP32 read → E22 TX
E22 RX → ESP32 write → Rover F9P UART2 RX
```

No RTCM parsing in v1 — transparent byte pipe minimizes latency and bugs.

## Bench test procedure

1. Connect both units on bench; log byte count base TX vs rover RX (should match ±0).
2. Walk test with rover powered, monitor RTK fix state vs distance.
3. At 800 m, verify **RTK fixed** held ≥ 5 min while walking.

Document results in [[System Integration Checklist]].

## Regulatory

US: 915 MHz ISM Part 15. Use FCC-certified E22 module and approved antenna. EU requires 868 MHz variant and duty cycle compliance.

---

#status/review

## Links

- [[ADR-002-radio-e22-900]]
- [[Base Station Design]]
- [[Rover Design]]
