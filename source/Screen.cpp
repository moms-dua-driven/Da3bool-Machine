#include "../Headers/Screen.h"

void Screen::write(uint8_t value) {
  output += static_cast<char>(value);
}

string Screen::getContent() const {
  return output;
}

void Screen::clear() {
  void clear();
  {
    output.clear();
  }
}
