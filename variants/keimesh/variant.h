/*
 * KeiMesh: Pro Micro nRF52840 + Elecrow LR1262 (SX1262), SH1106 OLED,
 * WS-003CB scroll wheel, CH32V003 multi-tap I2C keypad and a buzzer.
 *
 * Pins use raw nRF52840 GPIO numbers (P0.n = n, P1.n = 32 + n).
 *
 * | Pin   | Function       |     | Pin   | Function      |
 * | ----- | -------------- | --- | ----- | ------------- |
 * | P0.06 | Serial2 RX     |     | P0.31 | Battery sense |
 * | P0.08 | Serial2 TX     |     | P0.13 | 3V3_EN        |
 * | P0.20 | Serial1 TX     |     | P0.15 | LED           |
 * | P0.22 | Serial1 RX     |     |       |               |
 * | P0.17 | LoRa RXEN      |     | P0.29 | LoRa BUSY     |
 * | P1.00 | Buzzer         |     | P0.02 | LoRa MISO     |
 * | P0.11 | SCL            |     | P1.15 | LoRa MOSI     |
 * | P1.04 | SDA            |     | P1.13 | LoRa NSS      |
 * | P1.06 | PROG (JP1)     |     | P1.11 | LoRa SCK      |
 * | P1.07 | Wheel CW       |     | P0.10 | LoRa DIO1     |
 * | P1.02 | Wheel push     |     | P0.09 | LoRa RESET    |
 * | P1.01 | Wheel CCW      |     |       |               |
 *
 * P1.06 reaches the keypad's CH32V003 SWIO through JP1 and is left untouched.
 */

#pragma once

#include "WVariant.h"

#define VARIANT_MCK          (64000000ul)

#define USE_LFRC             // 32.768 kHz RC oscillator

////////////////////////////////////////////////////////////////////////////////
// Number of pins

#define PINS_COUNT           (48)
#define NUM_DIGITAL_PINS     (48)
#define NUM_ANALOG_INPUTS    (1)
#define NUM_ANALOG_OUTPUTS   (0)

////////////////////////////////////////////////////////////////////////////////
// Power

// Switched 3.3 V output that feeds the radio, display and keypad
#define PIN_3V3_EN           (13)        // P0.13

// 1M / 1.5M divider into P0.31
#define BATTERY_PIN          (31)        // P0.31
#define PIN_VBAT_READ        BATTERY_PIN
#define ADC_RESOLUTION       12

////////////////////////////////////////////////////////////////////////////////
// UART (spare pads, no GPS on the board)

#define PIN_SERIAL1_TX       (20)        // P0.20
#define PIN_SERIAL1_RX       (22)        // P0.22
#define PIN_SERIAL2_TX       (8)         // P0.08
#define PIN_SERIAL2_RX       (6)         // P0.06

////////////////////////////////////////////////////////////////////////////////
// I2C: SH1106 OLED (0x3C) and KeiMesh keypad (0x5E)

#define WIRE_INTERFACES_COUNT 1

#define PIN_WIRE_SDA         (32 + 4)    // P1.04
#define PIN_WIRE_SCL         (11)        // P0.11

////////////////////////////////////////////////////////////////////////////////
// SPI

#define SPI_INTERFACES_COUNT 1

#define PIN_SPI_MISO         (2)         // P0.02
#define PIN_SPI_MOSI         (32 + 15)   // P1.15
#define PIN_SPI_SCK          (32 + 11)   // P1.11
#define PIN_SPI_NSS          (32 + 13)   // P1.13

////////////////////////////////////////////////////////////////////////////////
// LED

#define PIN_LED              (15)        // P0.15
#define LED_PIN              PIN_LED
#define LED_BLUE             PIN_LED
#define LED_BUILTIN          PIN_LED
#define LED_STATE_ON         1

////////////////////////////////////////////////////////////////////////////////
// WS-003CB scroll wheel: separate CW and CCW contacts that each close once per
// detent (not quadrature), plus a push button. All active low.

#define PIN_WHEEL_CW         (32 + 7)    // P1.07
#define PIN_WHEEL_CCW        (32 + 1)    // P1.01
#define PIN_WHEEL_PUSH       (32 + 2)    // P1.02

#define PIN_BUTTON1          PIN_WHEEL_PUSH
#define BUTTON_PIN           PIN_BUTTON1

////////////////////////////////////////////////////////////////////////////////
// Buzzer (2.7 kHz, PWM)

#define KEIMESH_PIN_BUZZER   (32 + 0)    // P1.00

////////////////////////////////////////////////////////////////////////////////
// LoRa: Elecrow LR1262 (SX1262)

#define P_LORA_NSS           (32 + 13)   // P1.13
#define P_LORA_DIO_1         (10)        // P0.10
#define P_LORA_RESET         (9)         // P0.09
#define P_LORA_BUSY          (29)        // P0.29
#define P_LORA_MISO          (2)         // P0.02
#define P_LORA_SCLK          (32 + 11)   // P1.11
#define P_LORA_MOSI          (32 + 15)   // P1.15
#define SX126X_POWER_EN      PIN_3V3_EN
#define SX126X_RXEN          (17)        // P0.17
#define SX126X_TXEN          (-1)
// LR1262 wires DIO2 to its antenna switch and powers the TCXO from DIO3
#define SX126X_DIO2_AS_RF_SWITCH  true
#define SX126X_DIO3_TCXO_VOLTAGE  (1.8f)
