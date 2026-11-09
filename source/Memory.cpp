#include "../Headers/Memory.h"

#include <stdexcept>

Memory::Memory() {
  clear();
}

uint8_t Memory::read(int addr) {
  if (addr < 0 || addr >= n) {
    throw std::out_of_range("Memory address must be between 0 and 255");
  }
  return cells[addr];
}

void Memory::write(int addr, uint8_t value) {
  if (addr < 0 || addr >= n) {
    throw std::out_of_range("Memory address must be between 0 and 255");
  }
  if (addr == 0xFF) {
    screen.write(value);
  }
  else {
    cells[addr] = value;
  }
}

void Memory::clear() {
  for (int i = 0; i < n; i++) {
    cells[i] = 0;
  }
  screen.clear();
}

Screen &Memory::getScreen() {
  return screen;
}
