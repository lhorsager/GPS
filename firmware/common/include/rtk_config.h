#pragma once

#include <cstdint>

namespace rtk {

// NMEA GGA fix quality indicators
constexpr uint8_t FIX_NONE = 0;
constexpr uint8_t FIX_GPS = 1;
constexpr uint8_t FIX_DGPS = 2;
constexpr uint8_t FIX_RTK_FIXED = 4;
constexpr uint8_t FIX_RTK_FLOAT = 5;

constexpr uint32_t GNSS_BAUD = 115200;
constexpr uint32_t RADIO_BAUD = 115200;

// Minimum horizontal accuracy (mm) to allow mark-done without override
constexpr float MARK_MAX_HACC_MM = 15.0f;

}  // namespace rtk
