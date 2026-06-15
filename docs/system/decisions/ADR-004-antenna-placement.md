---
status: accepted
date: 2026-06-13
deciders: project
---

# ADR-004: Multi-band antennas with rover-on-stick placement

## Context

1 cm RTK requires stable carrier phase. Antenna quality and multipath dominate error budget more than MCU choice.

## Decision

1. **Both units:** dual-band (L1/L2) active or passive antenna matched to ZED-F9P (GPS L1/L2, GLONASS G1/G2, Galileo E1/E5b).
2. **Base:** pole mount **1.5–2 m** above ground, **ground plane** under antenna, clear 15° elevation mask.
3. **Rover:** antenna at **top of survey stick** (1.2–2 m); handheld UI **below** — separates body multipath from phase center.

## Options considered

| Antenna | ~Cost | Notes |
|---------|-------|-------|
| **u-blox ANN-MB-00** | $90 | Reference design match, excellent |
| **BN-357BH** / similar | $35 | Popular budget dual-band, good for prototype |
| Single-band L1 | $15 | **Insufficient** for reliable 1 cm in partial sky |

**Prototype BOM uses BN-357BH-class** with upgrade path to ANN-MB-00.

**Update (partial trees):** Default BOM to **ANN-MB-00** on both units when operating in open + wooded sites ([[Field Environment]]).

## Consequences

- Document **phase center offset** from stick tip in [[Rover Design]].
- Cable loss: use **≤ 3 dB** at L2; keep base radio antenna away from GNSS feed.

## Links

- [[Mechanical Requirements]]
- [[Enclosure Overview]]
