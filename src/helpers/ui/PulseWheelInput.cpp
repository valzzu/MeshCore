#include "PulseWheelInput.h"

PulseWheelInput* PulseWheelInput::_instance = nullptr;

void PulseWheelInput::isrNext() {
  if (_instance) _instance->onEdge(_instance->_next);
}

void PulseWheelInput::isrPrev() {
  if (_instance) _instance->onEdge(_instance->_prev);
}

void PulseWheelInput::onEdge(Contact& c) {
  uint32_t now = millis();
  bool quiet = (now - c.last_edge) >= _settle_ms;
  c.last_edge = now;
  if (quiet && digitalRead(c.pin) == LOW && c.clicks < 255) {
    c.clicks++;
  }
}

bool PulseWheelInput::takeClick(Contact& c) {
  bool taken = false;
  noInterrupts();
  if (c.clicks > 0) {
    c.clicks--;
    taken = true;
  }
  interrupts();
  return taken;
}

bool PulseWheelInput::begin() {
  if (_next.pin < 0 || _prev.pin < 0) return false;

  _instance = this;
  pinMode(_next.pin, INPUT_PULLUP);
  pinMode(_prev.pin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(_next.pin), isrNext, CHANGE);
  attachInterrupt(digitalPinToInterrupt(_prev.pin), isrPrev, CHANGE);
  _ready = true;
  return true;
}

RotaryInputEvent PulseWheelInput::poll() {
  if (!_ready && !begin()) return RotaryInputEvent::None;

  if (takeClick(_next)) return RotaryInputEvent::Next;
  if (takeClick(_prev)) return RotaryInputEvent::Prev;
  return RotaryInputEvent::None;
}
