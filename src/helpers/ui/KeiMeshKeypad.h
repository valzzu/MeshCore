#pragma once

#include <Arduino.h>
#include <Wire.h>

#ifndef KEIMESH_KB_ADDR
  #define KEIMESH_KB_ADDR 0x5E
#endif

// KeiMesh 4x3 phone keypad: a CH32V003 does the matrix scan and multi-tap, and queues
// CardKB-style key codes (ASCII, 0x08, 0x0d, 0x1b, 0xb4-0xb7) in a FIFO read over I2C.
// Protocol: https://github.com/valzzu/KeiMesh-Keypad-Firmware
class KeiMeshKeypad {
public:
  static constexpr uint8_t REG_ID = 0x00;
  static constexpr uint8_t REG_FIFO_COUNT = 0x02;
  static constexpr uint8_t REG_FIFO = 0x03;
  static constexpr uint8_t REG_CMD = 0x09;

  static constexpr uint8_t ID_VALUE = 0x4B;   // 'K'
  static constexpr uint8_t CMD_RESET = 0x01;  // clear the FIFO

  // Key codes the keypad sends
  static constexpr uint8_t CODE_BACKSPACE = 0x08;
  static constexpr uint8_t CODE_ENTER = 0x0D;
  static constexpr uint8_t CODE_ESC = 0x1B;
  static constexpr uint8_t CODE_LEFT = 0xB4;
  static constexpr uint8_t CODE_UP = 0xB5;
  static constexpr uint8_t CODE_DOWN = 0xB6;
  static constexpr uint8_t CODE_RIGHT = 0xB7;

  // Returns true if the keypad answered with the right ID. A missing keypad is
  // retried quietly by readKey().
  bool begin(TwoWire& wire = Wire, uint8_t addr = KEIMESH_KB_ADDR);

  // Pops the oldest queued key code into key; false if none is queued.
  bool readKey(uint8_t& key);

private:
  bool readRegister(uint8_t reg, uint8_t* buf, uint8_t len);
  bool writeRegister(uint8_t reg, uint8_t value);

  TwoWire* _wire = nullptr;
  uint8_t _addr = KEIMESH_KB_ADDR;
  bool _reset_pending = false;
};
