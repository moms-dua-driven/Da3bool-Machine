#include "../Headers/Instruction.h"

Instruction::Instruction(uint16_t raw) : raw(raw) {
  opcode = static_cast<Opcode>((raw >> 12) & 0xF);
  r = (raw >> 8) & 0xF;
  s = (raw >> 4) & 0xF;
  t = raw & 0xF;
  xy = raw & 0xFF;
}

uint16_t &Instruction::getRaw() {
  return raw;
}

Opcode &Instruction::getOpcode() {
  return opcode;
}

uint8_t &Instruction::getR() {
  return r;
}

uint8_t &Instruction::getS() {
  return s;
}

uint8_t &Instruction::getT() {
  return t;
}

uint8_t &Instruction::getXY() {
  return xy;
}
