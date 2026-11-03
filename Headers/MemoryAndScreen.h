#pragma once

#include <cstdint>
#include <stdexcept>
#include <string>
using namespace std;

class Screen {
private:
  string output = "";

public:
  void write(uint8_t value) { output += to_string(value) + "\n"; }
  string getContent() const { // const because it only displays data
    return output;
  }
  void clear() { output = ""; }
};

class MemoryAndScreen {
private:
  int const n = 256;
  uint8_t cells[256];
  Screen screen;

public:
  MemoryAndScreen() // to initialize each cell by # (# means that the reg of
                    // index i is empty)
  {
    for (int i = 0; i < n; i++) {
      cells[i] = '#';
    }
  }
  uint8_t read(int addr) {
    if (addr >= 0 and addr < n) {
      return cells[addr];
    }
    throw out_of_range("Out of boundry");
  }

  void write(int addr, uint8_t value) {
    if (addr >= 0 and addr < 256) {
      if (addr == 0xFF) {
        screen.write(value);
      } else {
        cells[addr] = value;
      }
    } else {
      throw out_of_range("Out of boundry");
    }
  }

  void clear() {
    for (int i = 0; i < n; i++) {
      cells[i] = '#'; // # means that the cell of index i is empty
    }
  }
  Screen &getScreen() { // allows us to access Screen methods
    return screen;
  }
};
