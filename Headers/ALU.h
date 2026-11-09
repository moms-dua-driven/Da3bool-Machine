#pragma once
#include <cstdint>
using namespace std;

class ALU {
  public:
    static uint8_t addInt(int a,
      int b);

    static uint8_t addFloat(uint8_t a,
      uint8_t b);

    static uint8_t bitAnd(int a,
      int b);

    static uint8_t bitOr(int a,
      int b);

    static uint8_t bitXor(int a,
      int b);

    static uint8_t rotateRight(uint8_t value,
      int steps);

    static uint8_t encodeFloat(double value);

    static double decodeFloat(uint8_t value);
};
