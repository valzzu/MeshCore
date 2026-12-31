#include <Arduino.h>
#include <Wire.h>

#include "KeiMeshBoard.h"

void KeiMeshBoard::begin() {
  NRF52BoardDCDC::begin();

  pinMode(PIN_VBAT_READ, INPUT);
  pinMode(PIN_WHEEL_PUSH, INPUT_PULLUP);

  // Radio, display and keypad all hang off the switched 3V3 rail
  pinMode(PIN_3V3_EN, OUTPUT);
  digitalWrite(PIN_3V3_EN, HIGH);
  delay(10);   // let the rail and the SX1262 come up

  Wire.setPins(PIN_WIRE_SDA, PIN_WIRE_SCL);
  Wire.begin();
}

void KeiMeshBoard::shutdownPeripherals() {
  NRF52Board::shutdownPeripherals();

  digitalWrite(KEIMESH_PIN_BUZZER, LOW);
  digitalWrite(PIN_LED, !LED_STATE_ON);

  // Cut the radio, display and keypad
  Wire.end();
  digitalWrite(PIN_3V3_EN, LOW);

  // Wake from SYSTEMOFF on the scroll-wheel push
  nrf_gpio_cfg_input(PIN_WHEEL_PUSH, NRF_GPIO_PIN_PULLUP);
  nrf_gpio_cfg_sense_set(PIN_WHEEL_PUSH, NRF_GPIO_PIN_SENSE_LOW);
}
