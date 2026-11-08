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
    Memory() // to initialize each cell by # (# means that the reg of index i is empty)
    {
      for (int i = 0; i < n; i++) {
        cells[i] = NULL;
      }
    }


    uint8_t read(int addr) {
      return cells[addr];
    }

    void write(int addr,
      uint8_t value) {
      if (addr == 0xFF) {
        screen.write(value);
      }
      else {
        cells[addr] = value;
      }
    }

    void clear() {
      for (int i = 0; i < n; i++) {
        cells[i] = '#'; // # means that the cell of index i is empty
      }
    }

    Screen &getScreen() {
      // allows us to access Screen methods
      return screen;
    }
};
