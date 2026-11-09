#pragma once

#include <cstdint>

using namespace std;

class Registers {
private:
  static int const n = 16;
  uint8_t reg[n];

public:
  Registers();
  uint8_t read(int index) const;
  void write(int index, uint8_t value);
  void clear();
};
