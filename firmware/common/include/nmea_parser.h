#pragma once

#include <Arduino.h>

struct GgaFix {
  bool valid = false;
  double lat = 0;
  double lon = 0;
  double alt = 0;
  uint8_t fixQuality = 0;
  float hdop = 99.0f;
  uint8_t satellites = 0;
};

class NmeaParser {
 public:
  void feed(uint8_t byte);
  const GgaFix& latest() const { return fix_; }

 private:
  String line_;
  GgaFix fix_;
  void parseLine(const String& line);
  static double parseDegreeMinutes(const String& field, char hemi);
};
