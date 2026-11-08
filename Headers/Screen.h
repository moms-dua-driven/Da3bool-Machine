#pragma once
#include <cstdint>
#include <string>
using namespace std;

class Screen {
  private:
    string output;

  public:
    // Writing to memory address FF prints the character with that code.
    void write(uint8_t value) { output += to_string(value)+"\n"; }

    string getContent() const { return output; }

    void clear() { output.clear(); }
};
