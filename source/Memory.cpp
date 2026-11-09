#include "../Headers/Memory.h"

Memory::Memory() {
  for (int i = 0; i < n; i++) {
    cells[i] = NULL;
  }
}

uint8_t Memory::read(int addr) {
  return cells[addr];
}

void Memory::write(int addr, uint8_t value) {
  if (addr == 0xFF) {
    screen.write(value);
  }
  else {
    cells[addr] = value;
  }
}

void Memory::clear() {
  for (int i = 0; i < n; i++) {
    cells[i] = '#';
  }
}

Screen &Memory::getScreen() {
  return screen;
}
