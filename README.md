# GPS RTK Solution

US field stakeout: **battery base** (solar-ready), **7" battery rover**, ~1 cm RTK in open fields.

## Documentation

Open [`docs/`](docs/) in Obsidian → [[Home]] → [[Solution Overview]] · [[Field Environment]]

## Firmware

```bash
cd firmware
pio run -e base -e rover
```

## Design highlights (v1.1)

| Item | Choice |
|------|--------|
| Region | US — **915 MHz** E22-900T22D |
| Base power | 12 V battery (~12–18 h), solar provision later |
| Rover display | **7"** Waveshare ESP32-S3-Touch-LCD-7 |
| Rover power | 2× 18650 (~6–8 h @ 50% brightness) |
| Trees | ANN-MB-00 antennas; 400 m radio derating |

Estimated BOM: **~$882** — [BOM](docs/hardware/BOM.md)
