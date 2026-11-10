#pragma once
#include <cstdint>
using namespace std;

enum class Opcode : uint8_t {
  LOAD_MEM = 0x1,
  LOAD_IMM = 0x2,
  STORE = 0x3,
  MOVE = 0x4,
  ADD_INT = 0x5,
  ADD_FLOAT = 0x6,
  OR = 0x7,
  AND = 0x8,
  XOR = 0x9,
  ROTATE = 0xA,
  JUMP_EQ = 0xB,
  HALT = 0xC,
};

class Instruction {
  private:
    uint16_t raw;
    Opcode opcode;
    uint8_t r, s, t, xy;

  public:
    Instruction(uint16_t raw);

    uint16_t &getRaw();

    Opcode &getOpcode();

    uint8_t &getR();

    uint8_t &getS();

    uint8_t &getT();

    uint8_t &getXY();
};
