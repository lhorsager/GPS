# Hardware Test Plan

Verification and validation for hardware subsystems.

## Test categories

| Category | Examples |
|----------|----------|
| Bring-up | Power rails, clock, JTAG/SWD, module communication |
| RF | Return loss, cable loss, C/N0 vs reference antenna |
| Environmental | Temperature chamber, vibration (if required) |
| EMC | Pre-compliance radiated/conducted |
| Reliability | Thermal cycling, connector mate cycles |

## Test cases

| ID | Description | Requirement | Method | Pass criteria |
|----|-------------|-------------|--------|---------------|
| HW-T-001 | Cold boot current draw | NFR-003 | DMM / scope | ≤ ___ mA |
| HW-T-002 | GNSS signal acquisition | FR-002 | Open-sky bench | Fix within ___ s |

Add rows using the [[Test Case]] template.

## Equipment

- Spectrum analyzer / VNA (TBD)
- GNSS simulator or roof antenna reference setup
- Environmental chamber (outsource or lab TBD)

---

#status/draft
