---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-001: u-blox ZED-F9P for base and rover GNSS

## Context

Need dual-frequency RTK with ~1 cm accuracy, reasonable cost, and firmware support on ESP32 without hosting a full RTK stack on the MCU.

## Decision

Use **u-blox ZED-F9P** on both base and rover (same module family for interoperability).

## Options considered

| Option | Pros | Cons | Verdict |
|--------|------|------|---------|
| **ZED-F9P** | On-module RTK, dual band, RTCM in/out, huge ecosystem | ~$150+ per module | **Selected** |
| Unicore UM980 | Lower module cost, strong specs | Smaller ESP32 example base, less doc | Backup option |
| NEO-M8P | Very cheap | Single band, weaker RTK, insufficient for 1 cm in tough sky | Rejected |
| Host RTKLIB on ESP32 | Maximum control | ESP32 too weak for reliable real-time RTK + UI | Rejected |

## Consequences

- Use **u-center** or **UBX** commands for base/rover profiles (see [[RTK Stack]]).
- UART budget: UART1 for ESP32↔F9P navigation; UART2 for RTCM (base out, rover in).
- SparkFun GPS-RTK2, ArduSimple simpleRTK2B, or custom PCB with ZED-F9P module.

## Links

- [[Requirements]] FR-001, FR-003
- [[Hardware Overview]]
- Datasheet: ZED-F9P Integration Manual (u-blox UBX-18010802)
