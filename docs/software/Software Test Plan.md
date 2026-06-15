# Software Test Plan

Tests for host applications and SDK.

## Test areas

| Area | Examples |
|------|----------|
| SDK | Connect, configure, parse telemetry |
| UI | Workflows, error handling, offline device |
| Compatibility | OS versions, USB drivers |
| Update | Firmware flash success / rollback |

## Test cases

| ID | Description | Pass criteria |
|----|-------------|---------------|
| SW-T-001 | Connect via USB and read status | Status within ___ s |
| SW-T-002 | Apply config and verify persistence | Matches after reboot |

---

#status/draft
