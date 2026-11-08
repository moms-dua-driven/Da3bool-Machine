// #include <algorithm>
#include <bitset>
#include <cmath>
#include <cstdint>
#include <iostream>
// #include <bits/stdc++.h>

// #include "./ALU.h"
using namespace std;


double decodeFloat (uint8_t a){

  string value = to_string(a);
  double num, exp, mant;
  string biExp, biMant = "0.";

  // setting the sign part
  if (value[0] - 48 == 1) num = -num; // returns the unicode of 1||0, so had to subtract 48

  // setting the exponent part
  biExp += value.substr(1, 3);
  
  exp = stoi(biExp, nullptr, 2) - 4;  // returns the exponent value in excess 4

  // setting the mantissa part
  biMant += value.substr(4);

  // converting the mantissa from binary string to decimal double
  for (int i = 1; i < 5; i++) {
    int bit = biMant[i + 1] - 48;
    mant += bit * pow(2, -i);
  }

  // concatinating all three parts to get the final double value
  num = mant * pow(2, exp);
  return num;
}


// double decodeFloat (uint8_t a){
//   return
// }

int main() {
  uint8_t y = 0b01010101010;
  // y = decodeFloat(0x6B);
  cout << y << endl;
}