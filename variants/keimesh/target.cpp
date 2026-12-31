#include <Arduino.h>
#include "target.h"
#include <helpers/ArduinoHelpers.h>

KeiMeshBoard board;

RADIO_CLASS radio = new Module(P_LORA_NSS, P_LORA_DIO_1, P_LORA_RESET, P_LORA_BUSY, SPI);

WRAPPER_CLASS radio_driver(radio, board);

VolatileRTCClock fallback_clock;
AutoDiscoverRTCClock rtc_clock(fallback_clock);
EnvironmentSensorManager sensors;

#ifdef DISPLAY_CLASS
  DISPLAY_CLASS display;
  MomentaryButton user_btn(PIN_USER_BTN, 1000, true, true);
  #ifdef UI_HAS_ROTARY_INPUT
    PulseWheelInput rotary_input(PIN_WHEEL_CW, PIN_WHEEL_CCW);
  #endif
  #ifdef UI_HAS_KEIMESH_KEYPAD
    KeiMeshKeypad keypad;
  #endif
  UITask ui_task(&board, &display);
#endif

bool radio_init() {
  rtc_clock.begin(Wire);
  return radio.std_init(&SPI);
}

mesh::LocalIdentity radio_new_identity() {
  RadioNoiseListener rng(radio);
  return mesh::LocalIdentity(&rng);  // create new random identity
}
