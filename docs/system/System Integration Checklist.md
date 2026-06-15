# System Integration Checklist

Run this checklist **after any hardware, firmware, or RF change** to verify the full base + rover system still works together.

## How to use

- [ ] Copy this section into a field test log with date and git commit hash
- [ ] Fail any **Critical** item → do not deploy until fixed
- [ ] Link failures to ADR or design doc updates

---

## 1. BOM & identity

| Check | Critical | Pass |
|-------|----------|------|
| Both units use **ZED-F9P** (ADR-001) | ✓ | ☐ |
| Both radios are **E22-900T22D** same band (915 US) | ✓ | ☐ |
| Both GNSS antennas dual-band L1/L2 | ✓ | ☐ |
| Firmware built from same commit (`base` + `rover` envs) | ✓ | ☐ |
| Pin maps match [[System Interfaces]] and `pins_*.h` | ✓ | ☐ |

## 2. Radio link (bench)

| Check | Critical | Pass |
|-------|----------|------|
| M0/M1 transparent mode on both E22 | ✓ | ☐ |
| Identical channel, network ID, air rate ≥ 9.6 kbps | ✓ | ☐ |
| UART 115200 on ESP32 and E22 | ✓ | ☐ |
| Base TX byte count ≈ rover RX byte count (1 min test) | ✓ | ☐ |
| RTCM stream size ≤ 60% of air rate (see [[Radio Link]]) | ✓ | ☐ |

## 3. GNSS / RTK (bench, antennas outdoors)

| Check | Critical | Pass |
|-------|----------|------|
| Base completes survey-in or valid fixed position | ✓ | ☐ |
| Base outputs RTCM on UART2 (u-center or parser) | ✓ | ☐ |
| Rover receives RTCM into F9P UART2 | ✓ | ☐ |
| Rover achieves **RTK fixed** with base < 10 m away | ✓ | ☐ |
| Horizontal error vs known point ≤ **1.5 cm** (RTK fixed) | ✓ | ☐ |
| Float/none states show correctly on rover UI | | ☐ |

## 4. Range test (field)

| Check | Critical | Pass |
|-------|----------|------|
| RTK fixed maintained at **100 m** LOS | ✓ | ☐ |
| RTK fixed maintained at **400 m** LOS | ✓ | ☐ |
| RTK fixed maintained at **800 m** (0.5 mi) LOS ≥ 5 min | ✓ | ☐ |
| Obstructed path tested — document max usable range | | ☐ |

## 5. Rover UI & waypoints

| Check | Critical | Pass |
|-------|----------|------|
| Load 10-point JSON via USB | ✓ | ☐ |
| Distance/bearing updates at 5 Hz | ✓ | ☐ |
| MARK DONE blocked when not RTK fixed | ✓ | ☐ |
| MARK DONE writes CSV row with plausible LLH | ✓ | ☐ |
| Completed points show checkmark; advances to next | ✓ | ☐ |

## 6. Power & mechanical

| Check | Critical | Pass |
|-------|----------|------|
| Base runs 24 h from 12 V without reset | | ☐ |
| Rover ≥ 8 h on full battery | | ☐ |
| IP54 gaskets installed before outdoor test | | ☐ |
| GNSS antenna phase center documented on stick | ✓ | ☐ |
| Radio and GNSS antennas separated ≥ 30 cm | | ☐ |

## 7. Cross-document coherence

| Document | Matches implementation |
|----------|------------------------|
| [[BOM]] refs match ordered parts | ☑ (P0.2) |
| [[Field Environment]] reflected in FR-001b/FR-004 | ☑ |
| Base battery + LVC per [[ADR-007-base-battery-solar-ready]] | ☑ |
| Rover 7" board per [[ADR-006-rover-7in-display]] | ☑ |
| [[Base Station Design]] pins = `pins_base.h` | ☑ |
| [[Rover Design]] pins = `pins_rover.h` | ☑ |
| [[Radio Link]] RTCM set matches u-center profile | ☑ |
| [[Requirements]] FR-001–FR-011 testable | ☑ |
| `firmware/` builds (`base`, `rover`) | ☐ PlatformIO required on dev machine |

---

## Integration status log

| Date | Commit | Tester | Result | Notes |
|------|--------|--------|--------|-------|
| 2026-06-13 | design-v1.1 | design review | **Doc coherence pass** | US 915 MHz, battery base (solar-ready), 7" rover, tree derating, P0.2 BOM, pins_rover updated |
| — | — | — | Field test pending | Run sections 2–5 when parts arrive |

---

#status/review
