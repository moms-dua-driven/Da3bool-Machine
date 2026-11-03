#pragma once

using namespace std;

class Registers {
private:
  int const n = 16;
  uint8_t reg[16];

public:
  Registers() // to initialize each reg by # (# means that the reg of index i is
              // empty)
  {
    for (int i = 0; i < n; i++) {
      reg[i] = '#';
    }
  }
  uint8_t read(int index) const {
    if (index >= 0 and index < n) {
      return reg[index];
    }
    throw out_of_range("Out of boundry");
  }

  void write(int index, uint8_t value) {
    if (index >= 0 and index < n) {
      reg[index] = value;
    } else {
      throw out_of_range("Out of boundry");
    }
  }
  void clear() {
    for (int i = 0; i < 16; i++) {
      reg[i] = '#'; // # means that the reg of index i is empty
    }
  }
};
