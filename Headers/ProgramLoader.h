#pragma once

#include <cstdint>
#include <string>
#include <vector>

using namespace std;

class ProgramLoader {
  public:
    vector<uint16_t> parse(const string &fileName);
};
