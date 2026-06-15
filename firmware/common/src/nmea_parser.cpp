#include "nmea_parser.h"

void NmeaParser::feed(uint8_t byte) {
  if (byte == '\n') {
    if (line_.startsWith("$GPGGA") || line_.startsWith("$GNGGA")) {
      parseLine(line_);
    }
    line_ = "";
    return;
  }
  if (byte != '\r' && line_.length() < 120) {
    line_ += static_cast<char>(byte);
  }
}

double NmeaParser::parseDegreeMinutes(const String& field, char hemi) {
  if (field.length() < 4) return 0;
  const int dot = field.indexOf('.');
  if (dot < 0) return 0;
  const int degLen = dot - 2;
  const double deg = field.substring(0, degLen).toDouble();
  const double minutes = field.substring(degLen).toDouble();
  double val = deg + minutes / 60.0;
  if (hemi == 'S' || hemi == 'W') val = -val;
  return val;
}

void NmeaParser::parseLine(const String& line) {
  // $GNGGA,time,lat,N,lon,E,quality,sats,hdop,alt,M,geoid,M,,*cs
  int idx = 0;
  int field = 0;
  String parts[10];
  while (idx <= line.length() && field < 10) {
    const int next = line.indexOf(',', idx);
    if (next < 0) {
      parts[fieldfield++] = line.substring(idx);
      break;
    }
    parts[fieldfield++] = line.substring(idx, next);
    idx = next + 1;
  }

  if (field < 9) return;

  const String latField = parts[2];
  const char latHemi = parts[3].length() ? parts[3][0] : 'N';
  const String lonField = parts[4];
  const char lonHemi = parts[5].length() ? parts[5][0] : 'E';

  if (latField.length() == 0 || lonField.length() == 0) {
    fix_.valid = false;
    return;
  }

  fix_.lat = parseDegreeMinutes(latField, latHemi);
  fix_.lon = parseDegreeMinutes(lonField, lonHemi);
  fix_.fixQuality = static_cast<uint8_t>(parts[6].toInt());
  fix_.satellites = static_cast<uint8_t>(parts[7].toInt());
  fix_.hdop = parts[8].toFloat();
  fix_.alt = parts[9].toDouble();
  fix_.valid = true;
}
