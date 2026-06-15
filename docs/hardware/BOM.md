# BOM

Bill of materials — prototype rev **P0.2** (1 base + 1 rover). **US / 915 MHz.** Open + partial tree coverage.

## Base station assembly

| Ref | Qty | Description | Example MPN / source | Unit $ | Notes |
|-----|-----|-------------|----------------------|--------|-------|
| B1 | 1 | ZED-F9P breakout board | ArduSimple simpleRTK2B | 169 | UART to ESP32 |
| B2 | 1 | ESP32-WROOM-32 dev board | ESP32-DevKitC-32E | 8 | |
| B3 | 1 | E22-900T22D | EBYTE + adapter | 18 | **915 MHz US** |
| B4 | 1 | GNSS dual-band antenna | **u-blox ANN-MB-00** | 90 | Preferred for trees; BN-357 budget −$45 |
| B5 | 1 | GNSS ground plane kit | SparkFun GPS-15099 | 15 | |
| B6 | 1 | 915 MHz whip | 915 MHz 3 dBi SMA | 8 | |
| B7 | 1 | 12 V → 5 V buck 2 A | MP1584 module | 3 | |
| B8 | 1 | **12 V 6 Ah LiFePO4** | Bioenno B-B12V6A or SLA 7 Ah | 45–70 | v1 primary power |
| B9 | 1 | Power connector + fuse | Anderson SB50 + 2 A fuse | 12 | Reverse polarity protect |
| B10 | 1 | Low-voltage cutoff module | 12 V LVC ~10.8 V | 8 | Protect battery |
| B11 | 1 | Enclosure IP54 | ~180×120×80 mm | 22 | Battery tray or external pouch |
| B12 | 1 | Pole mount clamp | 1.25–2 in | 15 | |
| B13 | — | Wire, SMA, standoffs | — | 15 | |
| | | **Base subtotal** | | **~$428** | w/ ANN-MB-00 |
| | | **Solar (future v1.1)** | 20 W panel + GV-5 controller | +~85 | Not in v1 total |

## Rover assembly

| Ref | Qty | Description | Example MPN / source | Unit $ | Notes |
|-----|-----|-------------|----------------------|--------|-------|
| R1 | 1 | ZED-F9P breakout board | Same as B1 | 169 | |
| R2 | 1 | **ESP32-S3 + 7" LCD** | Waveshare ESP32-S3-Touch-LCD-7 | 64 | 800×480 RGB + touch |
| R3 | 1 | E22-900T22D | Same as B3 | 18 | Match base RF settings |
| R4 | 1 | GNSS antenna + cable | **ANN-MB-00** or BN-357 | 90 / 45 | Stick top mount |
| R5 | 2 | Physical buttons | 12 mm waterproof | 3 | MARK + MENU |
| R6 | 2 | 18650 cell 3000 mAh | Samsung/Panasonic | 16 | Parallel pack |
| R7 | 1 | 2P 18650 holder + PCB | Protected parallel | 8 | |
| R8 | 1 | USB-C charge module | 2P parallel safe charger | 8 | |
| R9 | 1 | 5 V boost 3 A | MT3608 or larger | 5 | |
| R10 | 1 | Handheld enclosure | ~190×130×55 mm | 28 | 7" window |
| R11 | 1 | Survey stick adapter | 1.25" clamp | 20 | |
| R12 | 1 | 915 MHz whip | Same as B6 | 8 | |
| R13 | 1 | Anti-glare film + sun hood | — | 10 | Outdoor readability |
| R14 | — | Wire, connectors | — | 15 | |
| | | **Rover subtotal** | | **~$454** | w/ ANN-MB-00 |

## System total

| | Cost |
|---|------|
| 1× Base + 1× Rover (P0.2) | **~$882** |
| Budget antenna option (BN-357 both) | **−$90** → ~$792 |
| 2 m survey pole (if needed) | +$40 |
| Future base solar kit | +~$85 |

## P0.2 changes from P0.1

| Change | Reason |
|--------|--------|
| 12 V battery + LVC on base | Battery-first, solar-ready |
| 7" integrated S3 LCD | User display requirement |
| 2× 18650 rover pack | 7" backlight runtime |
| ANN-MB-00 default | Partial tree multipath |

Cross-check: [[System Integration Checklist]] § BOM

---

#status/review
