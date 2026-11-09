#pragma once
#include <cstdint>
#include <string>

using namespace std;

class Screen {
  private:
    string output;

  public:
    void write(uint8_t value);

    string getContent() const;

    void clear();
};
