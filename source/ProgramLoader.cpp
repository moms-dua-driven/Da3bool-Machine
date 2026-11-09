#include "../Headers/ProgramLoader.h"

#include <cctype>
#include <fstream>
#include <stdexcept>

vector<uint16_t> ProgramLoader::parse(const string &fileName) {
  vector<uint16_t> instructions;
  ifstream inFile(fileName);
  if (!inFile) {
    throw runtime_error("Unable to open program file: " + fileName);
  }

  int counter = 0;
  string currentLine;
  while (getline(inFile, currentLine)) {
    if (!currentLine.empty() && currentLine.back() == '\r') {
      currentLine.pop_back();
    }

    if (!currentLine.empty()) {
      counter++;
      if (currentLine.length() != 4) {
        throw invalid_argument("Invalid Instruction length at line " +
          to_string(counter));
      }

      for (char &c: currentLine) {
        if (!isxdigit(c))
          throw invalid_argument("Invalid Instruction at line " +
            to_string(counter));
      }
      uint16_t line = stoi(currentLine, nullptr, 16);
      if (line > 0xC000 || line < 0x1000)
        throw invalid_argument("Invalid instruction at line " +
          to_string(counter));
      instructions.push_back(line);
    }
  }
  inFile.close();

  return instructions;
}
