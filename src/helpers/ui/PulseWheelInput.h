#pragma once

#include "RotaryInput.h"

// Scroll wheel with separate "next" and "prev" contacts that each close once per
// detent (not quadrature), such as the WS-003CB.
//
// Edges are caught by interrupt, so clicks are not lost while the UI is busy
// (pushing a frame to an I2C OLED takes tens of ms). A falling edge only counts as
// a click if the contact had been quiet for settle_ms, which rejects both press and
// release bounce. Only one instance is supported.
class PulseWheelInput : public RotaryInput {
public:
  PulseWheelInput(int8_t pin_next, int8_t pin_prev, uint8_t settle_ms = 8)
    : _settle_ms(settle_ms) {
    _next.pin = pin_next;
    _prev.pin = pin_prev;
  }

  bool begin() override;
  RotaryInputEvent poll() override;
  bool isReady() const override { return _ready; }

private:
  struct Contact {
    int8_t pin = -1;
    volatile uint8_t clicks = 0;
    volatile uint32_t last_edge = 0;
  };

  static PulseWheelInput* _instance;
  static void isrNext();
  static void isrPrev();
  void onEdge(Contact& c);
  bool takeClick(Contact& c);

  Contact _next, _prev;
  uint8_t _settle_ms;
  bool _ready = false;
};
