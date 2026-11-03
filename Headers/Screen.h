#pragma once
#include <cstdint>
#include <string>
using namespace std;

class Screen {
  private:
    string output;

  public:
    void write(uint8_t value) {
      output += to_string(value) + "\n";
    }

    string getContent() const {
      // const because it only displays data
      return output;
    }

    void clear() { output = ""; }
};
