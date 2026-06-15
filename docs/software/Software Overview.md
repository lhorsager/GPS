# Software Overview

Host-side applications, SDKs, and tooling for the GPS RTK device.

## Scope

- Device discovery and provisioning
- Configuration UI (modes, correction sources, output rates)
- Real-time monitor: fix status, accuracy, sky plot
- Log download and PPK workflow
- Firmware update orchestration
- Optional cloud / fleet management (future)

## Platform targets

| Platform | Priority | Notes |
|----------|----------|-------|
| Windows | TBD | Field laptops |
| Web | TBD | Local device UI if onboard HTTP |
| Mobile | TBD | Quick config in field |
| Linux / embedded host | TBD | Integration with vehicles / robots |

## Architecture sketch

```mermaid
flowchart LR
    UI[Config UI] --> SDK[Device SDK]
    MON[Monitor] --> SDK
    SDK --> DEV[Device firmware]
    LOG[Log tools] --> SDK
```

## Related

- [[Host API]]
- [[Software Test Plan]]
- [[Firmware Overview]]

## Repository

Application code will live in `/software` at repo root when initialized.

---

#status/draft
