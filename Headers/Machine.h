#pragma once
#include <string>
#include "CPU.h"
#include "Memory.h"
using namespace std;

class Machine {
  private:
    Memory memory;
    CPU cpu;

  public:
    Machine();

    void loadProgram(string &fileName,
      int startAddr);

    void step();

    void runAll(int maxCycle);

    void reset();

    CPU &getCpu();

    Memory &getMemory();

    Screen &getScreen();
};
