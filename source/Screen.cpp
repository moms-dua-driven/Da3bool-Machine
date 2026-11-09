#include "../Headers/Screen.h"

void Screen::write(uint8_t value) {
  output += to_string(value) + "\n";
}

string Screen::getContent() const {
  return output;
}

void Screen::clear() {
  output = "";
}
