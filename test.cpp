// #include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <string>
// #include <bits/stdc++.h>

// #include "./ALU.h"
using namespace std;

double decodeFloat(uint8_t a) {
  string value = bitset<8>(a).to_string();  // conveting a to binary string
  int exp = 0;
  double num = 0.0, mant = 0.0;
  string biExp, biMant = "0.";

  // setting the exponent part
  biExp += value.substr(1, 3);

  exp = stoi(biExp, nullptr, 2) -
        4;  // returns the exponent actual value from excess 4

  // setting the mantissa part
  biMant += value.substr(4, 4);

  // converting the mantissa from binary string to decimal double
  for (int i = 1; i < 5; i++) {
    int bit = biMant[i + 1] - 48;
    mant += bit * pow(2, -i);
  }

  // concatinating all three parts to get the final double value
  num = mant * pow(2, exp);

  // setting the sign part
  if (value[0] - 48 == 1)  // returns the unicode of 1||0, so had to subtract 48
    num = -num;

  return num;
}

uint8_t encodeFloat(double a) {
  short exp = 0;
  double mant = abs(a);
  string temp;
  bool sign = 0;
  uint8_t num;
  bitset<4> biMant;
  bitset<3> biExp;

  // Sign value
  if (a < 0) sign = 1;

  // Exponent & mantissa value
  while (true) {
    if (mant == 0) {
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

  exp += 4;
  biExp = exp;

  mant *= 16;
  biMant = mant;

  temp = to_string(sign) + biExp.to_string() + biMant.to_string();
  num = stoi(temp, nullptr, 2);

  return num;
}

int main() {
  double y = 0;
  // // y = to_string(y);
  // bitset <8> x = 11011011;
  // x << 1;
  // cout << x << '\n';
  // cout << x.to_string() << endl
  //      << (11011011 << 1) << endl;

  // cout << encodeFloat(y) << endl;
  cout << decodeFloat(encodeFloat(y)) << endl;
}