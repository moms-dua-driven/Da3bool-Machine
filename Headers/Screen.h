#pragma once
#include <cstdint>
#include <string>
#include <bits/stdc++.h>
using namespace std;

class Screen {
  private:
    string output;

  public:
    // Writing to memory address FF prints the character with that code.
    void write(uint8_t value) { output += static_cast<char>(value); }

    string getContent() const { return output; }

    void clear() { output.clear(); }
};
