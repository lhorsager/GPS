#include "radio_bridge.h"

void RadioBridge::begin(HardwareSerial& from, HardwareSerial& to,
                        uint32_t baud) {
  from_ = &from;
  to_ = &to;
  from_->begin(baud);
  to_->begin(baud);
}

void RadioBridge::poll() {
  if (!from_ || !to_) return;

  while (from_->available()) {
    const int b = from_->read();
    if (b < 0) break;
    to_->write(static_cast<uint8_t>(b));
    bytes_from_source_++;
    bytes_to_sink_++;
  }
}

void RadioBridge::resetCounters() {
  bytes_from_source_ = 0;
  bytes_to_sink_ = 0;
}
