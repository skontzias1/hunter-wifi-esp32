#pragma once
#include <Arduino.h>
#include <vector>

class HunterRoam {
public:
  HunterRoam(int pin) : _pin(pin) {
    pinMode(pin, OUTPUT);      // Must configure mode first on ESP32
    digitalWrite(pin, HIGH);   // Then drive HIGH for idle bus
  }

  void startZone(uint8_t zone, uint8_t minutes) {
    if (zone < 1 || zone > 48 || minutes > 240) return;

    std::vector<uint8_t> buf = {
      0xff, 0x00, 0x00, 0x00, 0x10, 0x00, 0x00, 0x04,
      0x00, 0x00, 0x01, 0x00, 0x01, 0xb8, 0x3f
    };

    hunterBitfield(buf, 9,  (zone > 12) ? 0x1 : 0x2, 2);
    hunterBitfield(buf, 23, zone + 0x17, 7);
    hunterBitfield(buf, 36, zone + 0x17, 7);
    hunterBitfield(buf, 49, zone + 0x23, 7);
    hunterBitfield(buf, 62, zone + 0x23, 7);
    hunterBitfield(buf, 75, zone + 0x2f, 7);
    hunterBitfield(buf, 88, zone + 0x2f, 7);
    hunterBitfield(buf, 31, minutes,      4);
    hunterBitfield(buf, 44, minutes >> 4, 4);
    hunterBitfield(buf, 57, minutes,      4);
    hunterBitfield(buf, 70, minutes >> 4, 4);
    hunterBitfield(buf, 83, minutes,      4);
    hunterBitfield(buf, 96, minutes >> 4, 4);
    hunterBitfield(buf, 109, zone - 1,   4);

    writeBus(buf, true);
  }

  void stopZone(uint8_t zone) { startZone(zone, 0); }

private:
  int _pin;
  static const uint32_t START_INTERVAL = 900;
  static const uint32_t SHORT_INTERVAL = 208;
  static const uint32_t LONG_INTERVAL  = 1875;

  void sendLow() {
    digitalWrite(_pin, HIGH); delayMicroseconds(SHORT_INTERVAL);
    digitalWrite(_pin, LOW);  delayMicroseconds(LONG_INTERVAL);
  }

  void sendHigh() {
    digitalWrite(_pin, HIGH); delayMicroseconds(LONG_INTERVAL);
    digitalWrite(_pin, LOW);  delayMicroseconds(SHORT_INTERVAL);
  }

  void writeBus(std::vector<uint8_t> buf, bool extrabit) {
    // Reset pulse uses delay() -> vTaskDelay, which requires interrupts enabled.
    // Disabling them here causes delay() to misbehave and the Hunter never
    // sees a valid reset, so it ignores the whole frame.
    digitalWrite(_pin, HIGH); delay(325);
    digitalWrite(_pin, LOW);  delay(65);

    // Only the microsecond-level bit banging needs interrupts off for timing.
    noInterrupts();
    digitalWrite(_pin, HIGH); delayMicroseconds(START_INTERVAL);
    digitalWrite(_pin, LOW);  delayMicroseconds(SHORT_INTERVAL);
    for (auto &b : buf)
      for (uint8_t i = 0; i < 8; i++, b <<= 1)
        (b & 0x80) ? sendHigh() : sendLow();
    if (extrabit) sendHigh();
    sendLow();
    interrupts();
  }

  void hunterBitfield(std::vector<uint8_t> &bits, uint8_t pos, uint8_t val, uint8_t len) {
    while (len-- > 0) {
      if (val & 0x1) bits[pos/8] |=  (0x80 >> (pos % 8));
      else           bits[pos/8] &= ~(0x80 >> (pos % 8));
      val >>= 1;
      pos++;
    }
  }
};

inline HunterRoam &get_hunter() {
  static HunterRoam h(4);
  return h;
}
