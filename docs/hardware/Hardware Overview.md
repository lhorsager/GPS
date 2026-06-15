# Hardware Overview

ESP32 + ZED-F9P + E22-900 dual-unit hardware.

## Units

| Unit | Doc | MCU | Key parts |
|------|-----|-----|-----------|
| Base | [[Base Station Design]] | ESP32-WROOM | F9P, E22, ground plane antenna |
| Rover | [[Rover Design]] | ESP32-S3 | F9P, E22, TFT, battery, stick antenna |

## Shared design rules

1. **Same radio module** on both units ([[ADR-002-radio-e22-900]])
2. **Same GNSS module family** ([[ADR-001-gnss-module-zed-f9p]])
3. Pin maps synchronized with firmware headers
4. Keep **915 MHz** away from GNSS RF path

## BOM

[[BOM]] — P0.1 prototype ~$742 system.

## Test

[[Hardware Test Plan]] · [[System Integration Checklist]]

---

#status/review
