#include "KeiMeshKeypad.h"

bool KeiMeshKeypad::begin(TwoWire& wire, uint8_t addr) {
  _wire = &wire;
  _addr = addr;

  uint8_t id = 0;
  bool found = readRegister(REG_ID, &id, 1) && id == ID_VALUE;

  // Drop keys pressed while the host was booting; readKey() retries until this lands
  _reset_pending = !writeRegister(REG_CMD, CMD_RESET);
  return found;
}

bool KeiMeshKeypad::readKey(uint8_t& key) {
  if (_reset_pending) {
    _reset_pending = !writeRegister(REG_CMD, CMD_RESET);
    return false;
  }
  uint8_t count = 0;
  if (!readRegister(REG_FIFO_COUNT, &count, 1) || count == 0) {
    return false;
  }
  return readRegister(REG_FIFO, &key, 1);
}

bool KeiMeshKeypad::readRegister(uint8_t reg, uint8_t* buf, uint8_t len) {
  if (!_wire) return false;
  _wire->beginTransmission(_addr);
  _wire->write(reg);
  if (_wire->endTransmission() != 0) return false;
  if (_wire->requestFrom(_addr, len) != len) return false;
  for (uint8_t i = 0; i < len; i++) {
    buf[i] = _wire->read();
  }
  return true;
}

bool KeiMeshKeypad::writeRegister(uint8_t reg, uint8_t value) {
  if (!_wire) return false;
  _wire->beginTransmission(_addr);
  _wire->write(reg);
  _wire->write(value);
  return _wire->endTransmission() == 0;
}
