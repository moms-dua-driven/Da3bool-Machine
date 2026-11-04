#pragma once
#include <cstdint>

class ALU {
  private:


  public:
    uint8_t addInt(uint8_t a,
      uint8_t b);

    uint8_t addFloat(uint8_t a,
      uint8_t b);

    uint8_t bitAnd(uint8_t a,
      uint8_t b);

    uint8_t bitOr(uint8_t a,
      uint8_t b);

    uint8_t bitXor(uint8_t a,
      uint8_t b);

    uint8_t rotateRight(uint8_t a,
      uint8_t b);

    uint8_t encodeFloat(double a);

    double decodeFloat(uint8_t a);
};
