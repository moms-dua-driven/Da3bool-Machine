#pragma once
#include <cstdint>
#include <stdexcept>
using namespace std;

class Registers {
  private:
    static constexpr int N = 16;
    uint8_t reg[N];

  public:
    Registers() { clear(); }

    uint8_t read(int index) const {
      if (index>=0 and index < N) {
        return reg[index];
      }
      else {
        cout<<"OUT OF BOUNDARY\n";
        return 0;
      }
    }

    void write(int index, uint8_t value) {
      if (index>=0 and index < N) {
        reg[index]=value;
      }
      else {
        cout<<"OUT OF BOUNDARY\n";
      }
    }

    void clear() {
      for (int i=0;i<16;i++) {
        reg[i]=0;// # means that the reg of index i is empty
      }
    }

    static constexpr int size() { return N; }
};
