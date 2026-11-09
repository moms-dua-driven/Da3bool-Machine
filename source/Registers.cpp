#include "../Headers/Registers.h"
#include <stdexcept>

Registers::Registers() {
  for (int i = 0; i < n; i++) {
    reg[i] = '#';
  }
}

uint8_t Registers::read(int index) const {
  if (index >= 0 and index < n) {
    return reg[index];
  }
  throw out_of_range("Out of boundry");
}

void Registers::write(int index,
  uint8_t value) {
  if (index >= 0 and index < n) {
    reg[index] = value;
  }
  else {
    throw out_of_range("Out of boundry");
  }
}

void Registers::clear() {
  for (int i = 0; i < 16; i++) {
    reg[i] = '#';
  }
}
