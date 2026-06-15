# Field Environment — US deployment

Operating conditions: **open fields** and **partial tree coverage**. Region: **United States** → **915 MHz** ISM (E22-900T22D).

## RF / regulatory

| Item | Value |
|------|-------|
| Radio band | **915 MHz** FCC Part 15 |
| Module | E22-900T22D (FCC module ID per manufacturer label) |
| Max EIRP | Follow module + antenna datasheet; use approved whips |

## GNSS performance expectations

| Environment | Sky view | RTK fixed accuracy | Time to fixed | Notes |
|-------------|----------|-------------------|---------------|-------|
| **Open field** | > 90% | **~1–1.5 cm** horizontal | ≤ 2 min | Design target |
| **Scattered trees** | 60–80% | **~1–2 cm** when fixed | 2–5 min | Occasional **float** under branches |
| **Tree tunnel / heavy cover** | < 50% | Not guaranteed | May not fix | Do not mark points; relocate |

Under partial canopy the receiver may **cycle fixed ↔ float**. Rover UI must show fix state prominently; **MARK DONE** remains blocked unless RTK **fixed**.

## Antenna recommendation (updated)

For multipath under trees, prefer **u-blox ANN-MB-00** (or equivalent survey-grade L1/L2) on **both** base and rover over budget patch antennas.

| Unit | Placement |
|------|-----------|
| Base | Pole top + **ground plane**, clear of branches |
| Rover | **Stick top**, minimum 2 m above ground when possible |

## Radio range expectations

915 MHz penetrates foliage better than 2.4 GHz but still attenuates.

| Path | Expected reliable RTK link |
|------|---------------------------|
| Open line-of-sight | **800 m (0.5 mi)** per FR-004 |
| Scattered trees between base and rover | **300–500 m** (plan base location accordingly) |
| Dense forest | Not specified — test on site |

Place base at **high, open** edge of site with radio antenna away from metal pole obstructions.

## Power in the field

| Unit | v1 power |
|------|----------|
| Base | 12 V battery, 12–18 h (see [[ADR-007-base-battery-solar-ready]]) |
| Rover | 2× 18650, 6–8 h with 7" display at 50% brightness |

## Seasonal notes (US)

- Summer: enforce enclosure ventilation; derate battery in heat
- Winter: LiFePO4 preferred below 0 °C vs SLA; allow warm-up before survey-in

---

#status/approved

## Links

- [[Requirements]]
- [[Radio Link]]
- [[ADR-004-antenna-placement]]
