#pragma once

#include <MeshCore.h>
#include <Arduino.h>
#include <helpers/NRF52Board.h>

// mV per raw 12-bit count (3.6 V reference) through the 1M / 1.5M divider.
// 1.465 in theory; the divider's high impedance makes the ADC read low, so this
// uses the calibration the DIY Pro Micro uses in Meshtastic (1.73 x 0.879).
// Can be tuned at runtime with "set adc.multiplier".
#ifndef ADC_MULTIPLIER
  #define ADC_MULTIPLIER (1.52f)
#endif

class KeiMeshBoard : public NRF52BoardDCDC {
protected:
  float adc_mult = ADC_MULTIPLIER;

public:
  KeiMeshBoard() : NRF52Board("KeiMesh_OTA") {}
  void begin();
  void shutdownPeripherals() override;

  #define BATTERY_SAMPLES 8

  uint16_t getBattMilliVolts() override {
    analogReadResolution(12);

    uint32_t raw = 0;
    for (int i = 0; i < BATTERY_SAMPLES; i++) {
      raw += analogRead(PIN_VBAT_READ);
    }
    raw = raw / BATTERY_SAMPLES;
    return (adc_mult * raw);
  }

  bool setAdcMultiplier(float multiplier) override {
    adc_mult = (multiplier == 0.0f) ? ADC_MULTIPLIER : multiplier;
    return true;
  }

  float getAdcMultiplier() const override {
    return (adc_mult == 0.0f) ? ADC_MULTIPLIER : adc_mult;
  }

  const char* getManufacturerName() const override {
    return "KeiMesh";
  }
};
