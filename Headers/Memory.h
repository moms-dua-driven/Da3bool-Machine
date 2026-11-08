#pragma once
#include <cstdint>
#include <bits/stdc++.h>
#include <stdexcept>
#include "Screen.h"
using namespace std;

class Memory {
  private:
    static constexpr int N = 256;
    static constexpr int screenAddr = 0xFF;
    uint8_t cells[N];
    Screen screen;

  public:
    Memory() { clearCells(); }

    uint8_t read(int addr) const {
      if (addr>=0 and addr<N) {
        return cells[addr];
      }
      else {
        cout<<"OUT OF BOUNDARY\n";
        return 0;
      }
    }

    void write(int addr, uint8_t value) {
      if (addr>=0 and addr<N) {
        if (addr==screenAddr) {
          screen.write(value);
        }
        else {
          cells[addr]=value;
        }
      }
      else {
        cout<<"OUT OF BOUNDARY\n";
      }
    }

    void clearCells() {
      for (int i = 0; i < N; i++) cells[i] = 0;
    }

    void clear() {
      clearCells();
      screen.clear();
    }

    Screen &getScreen() { return screen; }
    static constexpr int size() { return N; }
};
