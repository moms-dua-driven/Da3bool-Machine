#pragma once

#include <cstdint>
#include <fstream>
#include <vector>
using namespace std;

class ProgramLoader {
  public:
    vector<uint16_t> parse(const string &fileName) {
      vector<uint16_t> instructions;
      ifstream inFile(fileName);
      int counter = 0;
      string currentLine;
      while (getline(inFile, currentLine)) {
        if (!currentLine.empty()) {
          counter++;
          // check if the line is a valid instruction
          if (currentLine.length() != 4) {
            throw invalid_argument("Invalid Instruction length at line " +
              to_string(counter));
          }

          // check if all digits are valid hex digits
          for (char &c: currentLine) {
            if (!isxdigit(c))
              throw invalid_argument("Invalid Instruction at line " +
                to_string(counter));
          }
          // convert the line to a 16-bit unsigned integer
          uint16_t line = stoi(currentLine, nullptr, 16);
          // check if the instruction is in the valid range
          if (line > 0xC000 || line < 0x1000)
            throw invalid_argument("Invalid instruction at line " +
              to_string(counter));
          instructions.push_back(line);
        }
      }
      inFile.close();

      return instructions;
    }
};
