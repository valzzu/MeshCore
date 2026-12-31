#include "variant.h"
#include "wiring_constants.h"
#include "wiring_digital.h"

// Identity map: Arduino pin n is nRF52840 GPIO n (P1.n = 32 + n)
const uint32_t g_ADigitalPinMap[] = {
  // P0
  0,  1,  2,  3,  4,  5,  6,  7,
  8,  9,  10, 11, 12, 13, 14, 15,
  16, 17, 18, 19, 20, 21, 22, 23,
  24, 25, 26, 27, 28, 29, 30, 31,

  // P1
  32, 33, 34, 35, 36, 37, 38, 39,
  40, 41, 42, 43, 44, 45, 46, 47
};

void initVariant() {
  // Keep the buzzer driver off until the UI takes the pin over
  pinMode(KEIMESH_PIN_BUZZER, OUTPUT);
  digitalWrite(KEIMESH_PIN_BUZZER, LOW);

  pinMode(PIN_LED, OUTPUT);
  digitalWrite(PIN_LED, !LED_STATE_ON);
}
