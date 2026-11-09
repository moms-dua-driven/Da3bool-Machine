#include "../Headers/ALU.h"

#include <bitset>
#include <cmath>
#include <cstdint>
#include <string>
using namespace std;

uint8_t ALU::addInt(int a, int b) { return a + b; }

uint8_t ALU::addFloat(uint8_t a, uint8_t b) {
  return encodeFloat(decodeFloat(a) + decodeFloat(b));
}

uint8_t ALU::bitOr(int a, int b) { return a | b; }

uint8_t ALU::bitAnd(int a, int b) { return a & b; }

uint8_t ALU::bitXor(int a, int b) { return a ^ b; }

uint8_t ALU::rotateRight(uint8_t value, int steps) {
  steps %= 8;
  if (steps < 0) {
    steps += 8;
  }
  if (steps == 0) {
    return value;
  }
  return (value >> steps) | (value << (8 - steps));
}

uint8_t ALU::encodeFloat(double value) {
  short exp = 0;
  double mant = abs(value);
  string temp;
  bool sign = false;
  uint8_t num;
  bitset<4> biMant;
  bitset<3> biExp;

  if (value == 0) return 0;

  // Setting sign value
  if (value < 0) sign = true;

  // Setting Exponent & Mantissa values
  while (true) {
    if (mant == 0.0) {  // special case
      mant = 0.5;
      exp = -4;
    }

    else if (mant >= 1) {
      mant /= 2;
      exp += 1;
    }

    else if (mant < 0.5) {
      mant *= 2;
      exp -= 1;
    }

    else
      break;
  }

  exp += 4;  // excess 4

  if (exp > 7) {  // overflow: use the largest possible value
    exp = 7;
    mant = 0.9375;  // 0.1111 in binary
  }

  if (exp < 0) {  // underflow: use the smallest possible value
    exp = 0;
    mant = 0.5;  // 0.1000 in binary
  }

  biExp = exp;

  mant *= 16;  // 2^4 to get the whole number part
  biMant = mant;

  temp = to_string(sign) + biExp.to_string() + biMant.to_string();
  num = stoi(temp, nullptr, 2);

  return num;
}

double ALU::decodeFloat(uint8_t value) {
  string strValue =
      bitset<8>(value).to_string();  // converting a to binary string
  int exp = 0;
  double num = 0.0, mant = 0.0;
  string biExp, biMant = "0.";

  // setting the exponent part
  biExp += strValue.substr(1, 3);

  exp = stoi(biExp, nullptr, 2) - 4;  // Exponent actual value from excess 4

  // setting the mantissa part
  biMant += strValue.substr(4, 4);

  // converting the mantissa from binary string to decimal double
  for (int i = 1; i < 5; i++) {
    int bit = biMant[i + 1] - 48;
    mant += bit * pow(2, -i);
  }

  // concatenating all three parts to get the final double value
  num = mant * pow(2, exp);

  // setting the sign part
  if (strValue[0] - 48 ==
      1)  // returns the unicode of 1||0, so had to subtract 48
    num = -num;

  return num;
}
