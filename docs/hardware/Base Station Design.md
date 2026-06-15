# Base Station Design

Stationary RTK base: GNSS + ESP32 + 915 MHz radio in pole-mounted enclosure. **US 915 MHz.** **Battery powered (v1)**, solar-ready (v1.1).

## Block diagram

```mermaid
flowchart TB
    BAT[12 V battery LiFePO4/SLA]
    SOLAR[Future: 12 V panel + controller]
    BAT --> PWR[12V → 5V buck + LVC]
    SOLAR -.-> PWR
    PWR --> ESP[ESP32-WROOM]
    PWR --> F9P[ZED-F9P]
    ANT[GNSS Antenna + ground plane] --> F9P
    F9P -->|UART1| ESP
    F9P -->|UART2 RTCM| ESP
    ESP -->|UART| E22[E22-900T22D]
    E22 --> RANT[915 MHz whip]
```

## Power architecture (v1)

| Stage | Part | Notes |
|-------|------|-------|
| Energy storage | **12 V 6 Ah LiFePO4** or 7 Ah SLA | Anderson SB50 or XT60 into enclosure |
| Protection | 2 A fuse, reverse polarity MOSFET | |
| Conversion | 12 V → 5 V buck (2 A) | Feeds F9P board 5 V pin |
| 3.3 V | ESP32 onboard, E22 from 3.3 V | |
| Low-voltage cutoff | 10.8 V (LiFePO4) | Prevents deep discharge |

### Solar-ready (future — no BOM v1)

Reserve in enclosure:

- Second cable gland **SOLAR IN** (panel leads)
- Mounting plate for **12 V charge controller** (e.g. Genasun GV-5, 20 W panel)
- Controller output wired to **same 12 V bus** as battery (standard controller diagram)

See [[ADR-007-base-battery-solar-ready]].

### Runtime

~350–450 mA @ 12 V average → **12–18 hours** on 6–7 Ah pack.

## Prototype architecture

**Phase 1 (dev boards):** ArduSimple **simpleRTK2B** + ESP32 dev board + E22 + **12 V battery pack**.

**Phase 2 (custom PCB):** Integrated power input, LVC, buck, ESP32-WROOM, F9P socket, E22, SMA.

## Pin map (prototype wiring)

| ESP32 GPIO | Function | Connect to |
|------------|----------|------------|
| GPIO16 | UART2 RX | F9P UART2 TX (RTCM out) |
| GPIO17 | UART2 TX | F9P UART2 RX (optional) |
| GPIO1 | UART0 TX | F9P UART1 RX |
| GPIO3 | UART0 RX | F9P UART1 TX |
| GPIO18 | UART1 TX | E22 RXD |
| GPIO19 | UART1 RX | E22 TXD |
| GPIO4 / 5 | Out | E22 M0 / M1 (LOW = transparent) |
| GPIO2 | LED | Survey / streaming status |

> Match `firmware/common/include/pins_base.h`.

## F9P base configuration

1. **Survey-in** until accuracy ≤ 2 m (open sky at pole top — allow extra time if nearby trees).
2. RTCM3 on **UART2** @ **115200** — MSM4 set per [[RTK Stack]].
3. Navigation rate **1 Hz**.

## Enclosure

- Pole clamp; electronics box at **1.5–2 m** with GNSS antenna above
- **Battery**: internal tray **or** external IP54 pouch on pole (reduces box size)
- 915 MHz whip on side; GNSS on top with ground plane
- **IP54**, desiccant, drain

See [[Enclosure Overview]].

## BOM

[[BOM#Base station assembly]]

## Firmware

`firmware/` env **`base`**: RTCM bridge, status LED.

---

#status/review

## Links

- [[Field Environment]]
- [[Radio Link]]
- [[System Integration Checklist]]
