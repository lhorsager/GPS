# RTK Stack

RTK positioning uses the **ZED-F9P internal engine** — ESP32 does not run RTKLIB.

## Roles

| Unit | F9P mode | Input | Output |
|------|----------|-------|--------|
| Base | Survey-in or fixed | GNSS observables | RTCM3 on UART2 |
| Rover | Rover | RTCM3 on UART2 + GNSS | NMEA/UBX on UART1 |

## Base RTCM profile (MSM4 bandwidth optimized)

Configured in u-center or via UBX `CFG-MSG` on boot:

| Message | Type | Rate |
|---------|------|------|
| 1005 | Stationary ARP | 1 Hz (0.2 Hz if bandwidth tight) |
| 1074 | GPS MSM4 | 1 Hz |
| 1084 | GLONASS MSM4 | 1 Hz |
| 1094 | Galileo MSM4 | 1 Hz |
| 1230 | GLONASS biases | 1 Hz |
| 1124 | BeiDou MSM4 | Optional — disable first if link saturated |

UART2: **115200 8N1**, RTCM3 out only.

## Rover profile

- UART2: RTCM3 **in** @ 115200
- UART1: **NMEA GGA + GST** @ 5 Hz (or UBX NAV-PVT @ 5 Hz)
- Dynamic platform: **Portable**

## Fix quality (rover UI)

| GGA quality | Meaning | UI |
|-------------|---------|-----|
| 4 | RTK fixed | Green — mark allowed |
| 5 | RTK float | Yellow — mark blocked |
| 1–2 | Autonomous/DGPS | Red — not for stakeout |

Constants in `firmware/common/include/rtk_config.h`.

## Baseline length

Spec: reliable RTK fixed up to **10 km+** with good link; this project tests to **800 m** per [[Requirements]] FR-004.

## References

- u-blox ZED-F9P Integration Manual UBX-18010802
- ArduSimple base configuration guide
- [[Radio Link]] bandwidth budget

---

#status/review
