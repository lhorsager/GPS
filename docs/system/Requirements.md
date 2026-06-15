# Requirements

ESP32 + ZED-F9P base/rover stakeout — **v1.1** (US, battery base, 7" rover, field trees).

## Product goals

- **~1 cm** horizontal when RTK **fixed** in **open** US field conditions, baseline ≤ **800 m**
- **Base:** battery powered, pole-mounted, **solar-ready** enclosure for future panel
- **Rover:** battery powered handheld on stick, **7" display**, waypoint check-off
- **Environment:** open areas + **partial tree coverage** (see [[Field Environment]])
- **No WiFi** for corrections link in the field
- Prototype BOM target: **< $950** (P0.2 ~$882 with survey antennas)

## Functional requirements

| ID | Requirement | Priority | Status |
|----|-------------|----------|--------|
| FR-001 | Horizontal ≤ **1.5 cm** (95%) RTK fixed, open sky, baseline ≤ 800 m | Must | Approved |
| FR-001b | Under **partial trees**, ≤ **2 cm** when fixed; float UI warning | Must | Approved |
| FR-002 | Time to RTK fixed ≤ **120 s** open sky; ≤ **300 s** partial trees | Must | Approved |
| FR-003 | Base RTCM 3.x → rover via 915 MHz radio | Must | Approved |
| FR-004 | Link ≥ **800 m** open LOS; ≥ **400 m** partial trees | Must | Approved |
| FR-005 | Rover **7"** display: waypoint list, distance, bearing | Must | Approved |
| FR-006 | Mark waypoint complete via button/touch | Must | Approved |
| FR-007 | Mark blocked unless RTK **fixed** (debug override OK) | Must | Approved |
| FR-008 | Log marked positions to rover storage | Should | Approved |
| FR-009 | Load waypoints via USB JSON before field | Must | Approved |
| FR-010 | Base survey-in on battery power | Must | Approved |
| FR-011 | Fix status: fixed / float / none on display | Must | Approved |
| FR-012 | Base runtime ≥ **12 h** on v1 battery | Must | Approved |

## Non-functional requirements

| ID | Requirement | Target |
|----|-------------|--------|
| NFR-001 | Operating temperature | −10 °C to +50 °C |
| NFR-002 | Ingress protection | IP54 |
| NFR-003 | Base power | **12 V battery** (6–7 Ah); solar input provision |
| NFR-004 | Rover power | **≥ 6 h** @ 50% backlight, 2× 18650 |
| NFR-005 | Regulatory | **FCC Part 15** 915 MHz US |
| NFR-006 | Boot | Base ≤ 60 s; rover UI ≤ 15 s (7" init) |

## Constraints

- Region: **United States** → E22-900T22D
- GNSS: ZED-F9P (ADR-001)
- Display: 7" 800×480 integrated S3 (ADR-006)
- Base power: battery v1, solar v1.1 (ADR-007)

## Traceability

| Requirement | Design | Test |
|-------------|--------|------|
| FR-001–004, FR-012 | [[Field Environment]], [[Base Station Design]], [[Radio Link]] | [[System Integration Checklist]] |
| FR-005–011 | [[Rover Design]], [[Firmware Architecture]] | [[Firmware Test Plan]] |
| NFR-003 | [[ADR-007-base-battery-solar-ready]] | HW-T-020 |

---

#status/approved
