# Solution Overview — ESP32 RTK Field Stakeout System

Cost-effective **US** base + rover RTK for ~**1 cm** in open fields (up to **~2 cm** under partial trees when fixed). **915 MHz** radio to **0.5 mi** open / **~0.25 mi** in scattered trees. **Battery base** (solar-ready), **battery rover** with **7" display**.

## Use case

| Role | Form factor | Power | Job |
|------|-------------|-------|-----|
| **Base** | Pole-mounted | **12 V battery** (solar later) | Survey-in, RTCM over radio |
| **Rover** | Handheld + stick | **2× 18650** | Waypoint stakeout, 7" UI, mark complete |

See [[Field Environment]] for open vs tree coverage expectations.

## Architecture (v1.1)

| Subsystem | Choice |
|-----------|--------|
| GNSS | ZED-F9P both units |
| Radio | E22-900T22D **915 MHz** both units |
| Base MCU | ESP32-WROOM |
| Rover UI | **ESP32-S3-Touch-LCD-7** (800×480) |
| Antennas | **ANN-MB-00** class recommended (trees) |
| Base power | 12 V LiFePO4/SLA → buck; solar gland reserved |
| Rover power | 2× 18650 parallel → 5 V boost |

## Accuracy & range

| Condition | Horizontal | Radio |
|-----------|------------|-------|
| Open field, RTK fixed | ~1–1.5 cm | 800 m |
| Partial trees, RTK fixed | ~1–2 cm | 400–500 m |
| RTK float | Do not mark | — |

## Cost estimate (P0.2)

| | Base | Rover |
|---|------|-------|
| Subtotal | ~$428 | ~$454 |
| **System** | | **~$882** |

Budget antennas (BN-357): ~**$792**.

## Documentation

- [[Field Environment]] — US, trees, range derating
- [[Base Station Design]] · [[Rover Design]] · [[BOM]]
- [[System Integration Checklist]]

---

#status/review
