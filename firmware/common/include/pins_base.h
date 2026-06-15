#pragma once

// Base station — ESP32-WROOM pin map
// Must match docs/hardware/Base Station Design.md

namespace pins {

// F9P UART1 — configuration / monitor (optional)
constexpr int F9P_UART1_RX = 3;
constexpr int F9P_UART1_TX = 1;

// F9P UART2 — RTCM output from base
constexpr int F9P_UART2_RX = 16;  // connect to F9P UART2 TX
constexpr int F9P_UART2_TX = 17;  // optional

// E22 radio — transparent UART
constexpr int RADIO_RX = 19;  // ESP RX <- E22 TXD
constexpr int RADIO_TX = 18;  // ESP TX -> E22 RXD
constexpr int RADIO_M0 = 4;
constexpr int RADIO_M1 = 5;

constexpr int STATUS_LED = 2;

}  // namespace pins
