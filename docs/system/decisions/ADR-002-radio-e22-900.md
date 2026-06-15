---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-002: EBYTE E22-900T22D for base–rover RTCM link

## Context

Must relay RTCM corrections **up to 0.5 mile** without WiFi/cellular. Typical optimized RTCM MSM4 stream ≈ **3–5 kbps** at 1 Hz.

## Decision

**EBYTE E22-900T22D** (SX1262, 915 MHz ISM, transparent UART) on **both** base and rover, identical firmware settings.

## Options considered

| Option | Range @ 0.5 mi | Throughput | Cost (pair) | Verdict |
|--------|----------------|------------|-------------|---------|
| **E22-900T22D** | Excellent margin at 22 dBm | 2.4 kbps air rate min; use 4.8–19.2 kbps settings | ~$36 | **Selected** |
| HC-12 (433 MHz) | OK at short range | 1.2 kbps default — tight for full MSM4 | ~$12 | Reject — margin too thin |
| 3DR / SiK 915 MHz | Industry standard for RTK | 64 kbps | ~$80–120 | Reject — cost |
| LoRa WAN / mesh | Long range | Latency + duty cycle issues | varies | Reject — complexity |
| WiFi / ESP-NOW | — | User excluded WiFi for field link | — | Out of scope v1 |

## Configuration notes

- **Transparent mode** — bytes in = bytes out (ESP32 does not parse RTCM).
- Match **UART baud** on E22 and ESP32 (115200 recommended).
- Set E22 **air data rate** ≥ 4.8 kbps; **max power** where regulations allow.
- Use **915 MHz** in US; **868 MHz** variant (E22-868T22D) for EU — **both units must match**.

## Consequences

- See [[Radio Link]] for bandwidth budget and bench test procedure.
- Antenna: **868/915 MHz whip** on radio module; keep away from GNSS antenna and USB noise.

## Links

- [[System Interfaces]]
- [[System Integration Checklist]] § Radio
