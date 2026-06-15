#include <Arduino.h>
#include <HardwareSerial.h>

#include "pins_base.h"
#include "radio_bridge.h"
#include "rtk_config.h"

HardwareSerial F9pRtcmSerial(2);
HardwareSerial RadioSerial(1);

RadioBridge bridge;

void setupRadioMode() {
  pinMode(pins::RADIO_M0, OUTPUT);
  pinMode(pins::RADIO_M1, OUTPUT);
  digitalWrite(pins::RADIO_M0, LOW);
  digitalWrite(pins::RADIO_M1, LOW);
}

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("GPS RTK Base — RTCM bridge");

  pinMode(pins::STATUS_LED, OUTPUT);

  setupRadioMode();

  F9pRtcmSerial.begin(rtk::RADIO_BAUD, SERIAL_8N1, pins::F9P_UART2_RX,
                      pins::F9P_UART2_TX);
  RadioSerial.begin(rtk::RADIO_BAUD, SERIAL_8N1, pins::RADIO_RX,
                    pins::RADIO_TX);

  bridge.begin(F9pRtcmSerial, RadioSerial, rtk::RADIO_BAUD);

  Serial.println("Bridge active: F9P UART2 -> E22 radio");
  Serial.println("Configure F9P for base survey-in + RTCM on UART2 @ 115200");
}

void loop() {
  bridge.poll();

  static uint32_t lastReport = 0;
  const uint32_t now = millis();
  if (now - lastReport >= 5000) {
    lastReport = now;
    digitalWrite(pins::STATUS_LED, !digitalRead(pins::STATUS_LED));
    Serial.printf("RTCM bytes forwarded: %lu\n", bridge.bytesToSink());
  }
}
