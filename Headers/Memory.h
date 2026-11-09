#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include "Screen.h"
using namespace std;

class Memory {
  private:
    int const n = 256;
    uint8_t cells[256];
    Screen screen;

  public:
    Memory();

    uint8_t read(int addr);

    void write(int addr,
      uint8_t value);

    void clear();

    Screen &getScreen();
};
