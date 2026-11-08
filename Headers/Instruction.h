#pragma once
#include <cstdint>

enum class Opcode : uint8_t {
  LOAD_MEM  = 0x1,
  LOAD_IMM  = 0x2,
  STORE     = 0x3,
  MOVE      = 0x4,
  ADD_INT   = 0x5,
  ADD_FLOAT = 0x6,
  OR        = 0x7,
  AND       = 0x8,
  XOR       = 0x9,
  ROTATE    = 0xA,
  JUMP_EQ   = 0xB,
  HALT      = 0xC,
};

// Instruction layout (4 hex digits):  O R S T   (O = opcode)
//   r  = 2nd digit, s = 3rd digit, t = 4th digit, xy = last two digits
class Instruction {
  private:
    uint16_t raw;
    Opcode opcode;
    uint8_t r, s, t, xy;

  public:
    Instruction(uint16_t raw) : raw(raw) {
      opcode = static_cast<Opcode>((raw >> 12) & 0xF);
      r  = (raw >> 8) & 0xF;
      s  = (raw >> 4) & 0xF;
      t  = raw & 0xF;
      xy = raw & 0xFF;
    }

    uint16_t getRaw() const { return raw; }
    Opcode getOpcode() const { return opcode; }
    uint8_t getR() const { return r; }
    uint8_t getS() const { return s; }
    uint8_t getT() const { return t; }
    uint8_t getXY() const { return xy; }
};
