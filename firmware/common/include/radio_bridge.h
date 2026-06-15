#pragma once

#include <HardwareSerial.h>

// Transparent UART bridge with optional byte counters for integration tests.
class RadioBridge {
 public:
  void begin(HardwareSerial& from, HardwareSerial& to, uint32_t baud);
  void poll();

  uint32_t bytesFromSource() const { return bytes_from_source_; }
  uint32_t bytesToSink() const { return bytes_to_sink_; }
  void resetCounters();

 private:
  HardwareSerial* from_ = nullptr;
  HardwareSerial* to_ = nullptr;
  uint32_t bytes_from_source_ = 0;
  uint32_t bytes_to_sink_ = 0;
};
