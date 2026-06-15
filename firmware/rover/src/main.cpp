#include <Arduino.h>
#include <HardwareSerial.h>
#include <LittleFS.h>

#include "nmea_parser.h"
#include "pins_rover.h"
#include "radio_bridge.h"
#include "rtk_config.h"
#include "waypoint.h"
#include "waypoint_nav.h"

HardwareSerial RadioSerial(0);
HardwareSerial F9pRtcmSerial(2);
HardwareSerial F9pNavSerial(1);

RadioBridge radioToF9p;
NmeaParser nmea;
WaypointStore waypoints;

bool debugAllowMarkWithoutFix = false;

void setupRadioMode() {
  pinMode(pins::RADIO_M0, OUTPUT);
  pinMode(pins::RADIO_M1, OUTPUT);
  digitalWrite(pins::RADIO_M0, LOW);
  digitalWrite(pins::RADIO_M1, LOW);
}

void setupButtons() {
  pinMode(pins::BTN_MARK, INPUT_PULLUP);
  pinMode(pins::BTN_MENU, INPUT_PULLUP);
}

bool buttonPressed(int pin) { return digitalRead(pin) == LOW; }

void handleSerialCommands() {
  static String line;
  while (Serial.available()) {
    const char c = static_cast<char>(Serial.read());
    if (c == '\n') {
      line.trim();
      if (line.startsWith("$WP,LOAD,")) {
        const String json = line.substring(9);
        if (waypoints.loadFromJson(json)) {
          waypoints.saveToFile();
          Serial.printf("Loaded %u waypoints\n",
                        static_cast<unsigned>(waypoints.points().size()));
        } else {
          Serial.println("ERR: invalid waypoint JSON");
        }
      } else if (line == "$WP,LIST") {
        for (const auto& wp : waypoints.points()) {
          Serial.printf("%d,%s,%.8f,%.8f,%s\n", wp.id, wp.name.c_str(), wp.lat,
                        wp.lon, wp.completed ? "done" : "open");
        }
      } else if (line == "$DEBUG,ALLOW_MARK,1") {
        debugAllowMarkWithoutFix = true;
      }
      line = "";
    } else if (c != '\r') {
      line += c;
    }
  }
}

void printStatus() {
  const GgaFix& fix = nmea.latest();
  const Waypoint* wp = waypoints.activePoint();

  Serial.print("FIX=");
  Serial.print(fix.valid ? fix.fixQuality : 0);
  if (wp) {
    Serial.printf(" WP=%s", wp->name.c_str());
    if (fix.valid) {
      const double dist =
          waypointDistanceMeters(*wp, fix.lat, fix.lon);
      const double brg =
          waypointBearingDegrees(*wp, fix.lat, fix.lon);
      Serial.printf(" dist=%.2fm brg=%.0f", dist, brg);
    }
  } else {
    Serial.print(" WP=none");
  }
  Serial.printf(" radio_rx=%lu\n", radioToF9p.bytesFromSource());
}

void handleButtons() {
  static uint32_t debounce = 0;
  if (millis() - debounce < 200) return;

  if (buttonPressed(pins::BTN_MARK)) {
    debounce = millis();
    const GgaFix& fix = nmea.latest();
    const bool rtkFixed =
        fix.valid && fix.fixQuality == rtk::FIX_RTK_FIXED;
    if (!rtkFixed && !debugAllowMarkWithoutFix) {
      Serial.println("MARK blocked: not RTK fixed (seek open sky / wait under trees)");
      return;
    }
    if (waypoints.markActiveComplete(fix.lat, fix.lon, fix.alt,
                                       fix.hdop * 1000.0f, fix.fixQuality)) {
      Serial.println("MARK OK");
    } else {
      Serial.println("MARK failed");
    }
  }

  if (buttonPressed(pins::BTN_MENU)) {
    debounce = millis();
    int idx = waypoints.activeIndex();
    if (idx + 1 < static_cast<int>(waypoints.points().size())) {
      waypoints.setActiveIndex(idx + 1);
    } else if (idx > 0) {
      waypoints.setActiveIndex(idx - 1);
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("GPS RTK Rover");

  pinMode(pins::STATUS_LED, OUTPUT);
  setupRadioMode();
  setupButtons();

  LittleFS.begin(true);
  waypoints.loadFromFile();

  RadioSerial.begin(rtk::RADIO_BAUD, SERIAL_8N1, pins::RADIO_RX,
                    pins::RADIO_TX);
  F9pRtcmSerial.begin(rtk::RADIO_BAUD, SERIAL_8N1, pins::F9P_UART2_RX,
                        pins::F9P_UART2_TX);
  F9pNavSerial.begin(rtk::GNSS_BAUD, SERIAL_8N1, pins::F9P_UART1_RX,
                     pins::F9P_UART1_TX);

  radioToF9p.begin(RadioSerial, F9pRtcmSerial, rtk::RADIO_BAUD);

  Serial.println("Ready. Upload waypoints: $WP,LOAD,{json}");
}

void loop() {
  radioToF9p.poll();

  while (F9pNavSerial.available()) {
    nmea.feed(static_cast<uint8_t>(F9pNavSerial.read()));
  }

  handleSerialCommands();
  handleButtons();

  static uint32_t lastStatus = 0;
  if (millis() - lastStatus >= 1000) {
    lastStatus = millis();
    printStatus();
    digitalWrite(pins::STATUS_LED, nmea.latest().fixQuality == rtk::FIX_RTK_FIXED);
  }
}
