---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-007: Battery-powered base, solar-ready enclosure

## Context

Base deploys in open US field sites. **Battery power for v1**; **solar augmentation later** without redesigning the enclosure or power tree.

## Decision

**v1:** **12 V battery** (LiFePO4 6 Ah preferred, or 12 V 7 Ah SLA) → fused input → **12 V → 5 V buck** → F9P + ESP32 + E22.

**Future solar:** Same 12 V bus fed by a **solar charge controller** (panel input on dedicated gland). Battery and solar in parallel on the 12 V rail per controller manufacturer wiring.

## Options considered

| Option | Pros | Cons | Verdict |
|--------|------|------|---------|
| **12 V battery + buck (v1)** | Simple, solar-ready with controller swap-in | Heavier than 4S lithium | **Selected v1** |
| USB power bank 5 V only | Cheap | Insufficient for all-day base + radio TX | Rejected for base |
| Solar day 1 | Unlimited runtime | Extra cost/complexity before validation | Defer to v1.1 |
| 4S 18650 DIY 14.8 V | Light | BMS + charging complexity | Optional later |

## Recommended v1 parts

| Item | Example |
|------|---------|
| Battery | Bioenno 12 V 6 Ah LiFePO4 or SLA 12 V 7 Ah |
| Connector | Anderson SB50 or XT60 to enclosure |
| Protection | 2 A fuse, reverse polarity diode/MOSFET |
| Low-voltage cutoff | 10.8 V (LiFePO4) / 10.5 V (SLA) — protect battery |
| Future solar | 20 W 12 V panel + Genasun GV-5 or similar MPPT/PWM |

## Runtime estimate

| Load | Current @ 12 V |
|------|----------------|
| F9P + ESP32 + E22 TX avg | ~350–450 mA |
| **6 Ah pack** | **~12–16 h** |
| **7 Ah SLA** | **~14–18 h** |

## Enclosure

- Internal tray for battery or external belt/pole-mounted battery in IP54 pouch
- Blank cover plate labeled **SOLAR IN** for future panel gland + controller mount

## Links

- [[Base Station Design]]
- [[Enclosure Overview]]
