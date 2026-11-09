#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
#include "Screen.h"
using namespace std;

class Memory {
  private:
    static constexpr int n = 256;
    uint8_t cells[n];
    Screen screen;

  public:
    Memory();

    uint8_t read(int addr);

    void write(int addr,
      uint8_t value);

    void clear();

    Screen &getScreen();
};
