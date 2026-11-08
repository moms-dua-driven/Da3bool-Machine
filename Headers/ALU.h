#pragma once
#include <cmath>
#include <cstdint>

class ALU {
  public:
    // Two's complement addition (wraps naturally on 8 bits)
    uint8_t addInt(uint8_t a, uint8_t b) { return static_cast<uint8_t>(a + b); }

    // Floating point addition on the 8-bit Vole format
    uint8_t addFloat(uint8_t a, uint8_t b) {
      return encodeFloat(decodeFloat(a) + decodeFloat(b));
    }

    uint8_t bitOr(uint8_t a, uint8_t b)  { return a | b; }
    uint8_t bitAnd(uint8_t a, uint8_t b) { return a & b; }
    uint8_t bitXor(uint8_t a, uint8_t b) { return a ^ b; }

    // Circular rotate right by 'steps' bits
    uint8_t rotateRight(uint8_t value, int steps) {
      steps &= 7;
      if (steps == 0) return value;
      return static_cast<uint8_t>((value >> steps) | (value << (8 - steps)));
    }

    // Format: 1 sign bit | 3 exponent bits (excess 4) | 4 mantissa bits
    // value = (-1)^sign * 0.mmmm(binary) * 2^(exp - 4)
    double decodeFloat(uint8_t v) {
      int sign = (v >> 7) & 1;
      int e = (v >> 4) & 0x7;
      int m = v & 0xF;
      if (e == 0 && m == 0) return 0.0;
      double val = std::ldexp(m / 16.0, e - 4);
      return sign ? -val : val;
    }

    uint8_t encodeFloat(double d) {
      if (d == 0.0 || std::isnan(d)) return 0;
      int sign = d < 0 ? 1 : 0;
      double a = std::fabs(d);
      int ex;
      double f = std::frexp(a, &ex);   // a = f * 2^ex, 0.5 <= f < 1
      int e = ex + 4;
      int m = static_cast<int>(f * 16); // truncated, always 8..15
      if (e <= 0) return 0;             // underflow -> 0
      if (e > 7) { e = 7; m = 15; }     // overflow -> largest magnitude
      return static_cast<uint8_t>((sign << 7) | (e << 4) | m);
    }
};
