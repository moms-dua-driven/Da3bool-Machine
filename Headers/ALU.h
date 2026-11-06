<<<<<<< HEAD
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
=======
#include <bits/stdc++.h>

#include <bitset>
using namespace std;

class ALU {
 public:
  ALU() {};
  ~ALU() {};

  uint8_t addInt(int a, int b) { return a + b; }

  uint8_t addFloat(uint8_t a, uint8_t b) {
    encodeFloat(a);
    return a + b; 
  }

  uint8_t bitOr(uint8_t a, uint8_t b) { return a | b; }

  uint8_t bitAnd(uint8_t a, uint8_t b) { return a & b; }

  uint8_t biXor(uint8_t a, uint8_t b) { return a ^ b; }

  uint8_t rotateRight(int value, int steps) { return value >> steps; }

  uint8_t encodeFloat(double value) {
    return (uint8_t)value;
  }
  double decodeFloat (uint8_t value){
    return (double)value;
  }
};
//   uint8_t
//   uint8_t
>>>>>>> cfbb54e (add ALU and ControlUnit headers)
