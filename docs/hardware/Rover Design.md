# Rover Design

Handheld RTK rover on survey stick: GNSS at top, **7" display** at hand height, battery powered.

## Physical layout

```
        [ GNSS Antenna ]  ← top of 1.2–2 m stick
              |
         [ Stick / pole ]
              |
    +---------------------------+
    |  7" TFT 800×480 + touch  |
    |  [MARK] [BACK]  (physical)|
    |  ZED-F9P + E22 radio      |
    |  2× 18650 battery         |
    +---------------------------+
         hand grip / shoulder strap
```

Raise stick for **tree gaps** — more sky view improves fix under partial canopy ([[Field Environment]]).

## Block diagram

```mermaid
flowchart TB
    BAT[2× 18650 parallel + USB-C charge] --> BOOST[5 V boost 3A]
    BOOST --> ESP[ESP32-S3 + 7 RGB LCD]
    BOOST --> F9P[ZED-F9P]
    ANT[GNSS on stick top] --> F9P
    E22[E22-900 RX] --> ESP
    ESP -->|RTCM| F9P
    F9P -->|NMEA| ESP
    ESP --> LCD[7 800×480 touch]
    ESP --> BTN[Physical buttons]
```

## Compute + display

**Primary:** [Waveshare ESP32-S3-Touch-LCD-7](https://www.waveshare.com/esp32-s3-touch-lcd-7.htm) (800×480, capacitive touch, 8 MB PSRAM).

| Feature | Spec |
|---------|------|
| Resolution | 800 × 480 |
| Touch | Capacitive — waypoint list tap-select |
| UI | Large distance/bearing, fix banner, point checklist |
| Physical buttons | **MARK DONE**, **BACK/MENU** (minimum for gloves) |

## Pin map (Waveshare expansion header)

Verify against **Waveshare ESP32-S3-Touch-LCD-7 pinout** before wiring. Provisional assignment using exposed GPIO:

| GPIO | Function | Connect to |
|------|----------|------------|
| GPIO17 | UART1 TX | F9P UART1 RX |
| GPIO18 | UART1 RX | F9P UART1 TX |
| GPIO8 | UART2 RX | (unused — F9P TX only) |
| GPIO9 | UART2 TX | F9P UART2 RX (RTCM in) |
| GPIO43 | UART0 TX | E22 RXD |
| GPIO44 | UART0 RX | E22 TXD |
| GPIO4 / 5 | Out | E22 M0 / M1 |
| GPIO38 | In | BTN_MARK (active low) |
| GPIO39 | In | BTN_MENU |
| GPIO2 | Out | STATUS_LED |

> Match `firmware/common/include/pins_rover.h`. Remap if your header differs.

**Alternative dev path:** ESP32-S3-DevKitC-1 + separate 7" RGB module — only if integrated board unavailable.

## F9P rover configuration

1. **UART2 in:** RTCM3 @ 115200
2. **UART1 out:** NMEA GGA + GSV @ 5 Hz
3. **Dynamic model:** Portable
4. Under trees: do **not** disable constellations — need satellites for re-fix

## UI behavior (7" layout)

| Area | Content |
|------|---------|
| **Header bar** | Fix: FIXED / FLOAT / NONE (color coded) |
| **Main** | Large distance (m), bearing (°), arrow to target |
| **Right panel** | Waypoint list with ✓ |
| **Footer** | Sat count, hAcc, job name |

**Touch:** tap row to select active waypoint.  
**MARK DONE:** physical button or on-screen (only when RTK fixed).  
**Under trees:** show “Seeking fixed…” when float — block mark.

## Power

| Rail | Load |
|------|------|
| 5 V | F9P ~200 mA, ESP32-S3 ~150 mA, E22 ~80 mA |
| 7" backlight | **200–400 mA** @ 5 V (brightness dependent) |
| **Total** | ~0.7–1.0 A @ 5 V |

**Battery:** **2× 18650 parallel** (6000 mAh @ 3.7 V ≈ 22 Wh) + 5 V **3 A** boost + USB-C charging (2S parallel charge board with protection).

| Brightness | Estimated runtime |
|------------|-------------------|
| 50% | **6–8 h** |
| 100% | **4–5 h** |

Auto-dim after idle; manual brightness in menu.

## Enclosure

- Face ~ **180 × 120 mm** for 7" glass
- IP54, anti-glare film, sun hood lip
- Stick clamp + optional shoulder strap
- Battery door, balanced weight toward hand

See [[Enclosure Overview]].

## BOM

[[BOM#Rover assembly]]

## Firmware

`firmware/` env **`rover`**: serial UI now; LVGL/LovyanGFX when display board arrives.

---

#status/review

## Links

- [[ADR-006-rover-7in-display]]
- [[Field Environment]]
- [[Firmware Architecture]]
