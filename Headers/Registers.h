#pragma once

#include <cstdint>

using namespace std;

class Registers {
private:
  int const n = 16;
  uint8_t reg[16];

public:
  Registers();
  uint8_t read(int index) const;
  void write(int index, uint8_t value);
  void clear();
};
