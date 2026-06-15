#pragma once

// Rover — ESP32-S3 on Waveshare ESP32-S3-Touch-LCD-7 (800×480 RGB)
// Verify GPIO against Waveshare pinout PDF before wiring.
// Docs: docs/hardware/Rover Design.md

namespace pins {

// F9P UART1 — NMEA/UBX
constexpr int F9P_UART1_RX = 18;
constexpr int F9P_UART1_TX = 17;

// F9P UART2 — RTCM input
constexpr int F9P_UART2_RX = 8;
constexpr int F9P_UART2_TX = 9;

// E22-900 radio (915 MHz US)
constexpr int RADIO_RX = 44;
constexpr int RADIO_TX = 43;
constexpr int RADIO_M0 = 4;
constexpr int RADIO_M1 = 5;

// 7" RGB LCD uses dedicated pins on Waveshare board — no SPI defines here.
// Display init via board BSP (LVGL/LovyanGFX when integrated).

// Physical buttons — active low (gloved use)
constexpr int BTN_MARK = 38;
constexpr int BTN_MENU = 39;

constexpr int STATUS_LED = 2;

}  // namespace pins
