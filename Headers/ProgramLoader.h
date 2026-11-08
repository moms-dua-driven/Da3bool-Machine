#pragma once
#include <cctype>
#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>
using namespace std;

class ProgramLoader {
  private:
    string fileName;

    static string trim(const string &s) {
      size_t b = 0, e = s.size();
      while (b < e && isspace(static_cast<unsigned char>(s[b]))) b++;
      while (e > b && isspace(static_cast<unsigned char>(s[e - 1]))) e--;
      return s.substr(b, e - b);
    }

  public:
    ProgramLoader() {}
    ProgramLoader(string fileName) : fileName(fileName) {}

    // One instruction per line (4 hex digits). Blank lines and ';' comments are skipped.
    vector<uint16_t> parse() {
      ifstream inFile(fileName);
      if (!inFile.is_open())
        throw runtime_error("Couldn't open file: " + fileName);

      vector<uint16_t> instructions;
      string line;
      int lineNo = 0;

      while (getline(inFile, line)) {
        lineNo++;
        size_t c = line.find(';');
        if (c != string::npos) line.erase(c);
        line = trim(line);
        if (line.empty()) continue;

        if (line.length() != 4)
          throw invalid_argument("Invalid instruction length at line " + to_string(lineNo));

        for (char ch : line)
          if (!isxdigit(static_cast<unsigned char>(ch)))
            throw invalid_argument("Invalid hex digit at line " + to_string(lineNo));

        uint16_t value = static_cast<uint16_t>(stoi(line, nullptr, 16));
        int opcode = value >> 12;
        if (opcode < 0x1 || opcode > 0xC)
          throw invalid_argument("Invalid opcode at line " + to_string(lineNo));

        instructions.push_back(value);
      }
      return instructions;
    }
};
