# GPS RTK — Project Home

> US field stakeout: battery base (solar-ready), 7" battery rover, ~1 cm open / partial trees.

## Solution summary

- **Base:** 12 V battery, 915 MHz RTCM, pole mount — [[Base Station Design]]
- **Rover:** 7" touch display on stick, 2× 18650 — [[Rover Design]]
- **Field:** [[Field Environment]] — open + scattered trees
- **Verify:** [[System Integration Checklist]]

## Quick links

### System
- [[Solution Overview]] · [[Field Environment]] · [[Requirements]]
- [[System Integration Checklist]]

### Hardware
- [[Base Station Design]] · [[Rover Design]] · [[BOM]] · [[Radio Link]]

### Decisions
- [[Decision Records Index]] (ADR-001–007)

## Project status

| Area | Phase | Notes |
|------|-------|-------|
| System | **Design v1.1** | US, battery, 7", trees |
| Hardware | BOM P0.2 | ~$882 system |
| Firmware | Scaffold | Display driver pending board |
| Integration | Doc pass | Field test when parts arrive |

## Resolved questions

- [x] Region: **US / 915 MHz**
- [x] Base: **battery v1**, solar-ready
- [x] Rover: **battery**, **7" display**
- [x] Environment: **open + partial trees**

## Open questions

- [ ] Survey-in only vs known monument for base?
- [ ] Maximum waypoint count per job?
- [ ] Internal vs external base battery packaging?

---

#status/review

