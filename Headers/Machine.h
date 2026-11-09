#pragma once
#include <string>
#include "../Headers/Memory.h"
#include "../Headers/CPU.h"
using namespace std;

class Machine {
  private:
    Memory memory;
    CPU cpu = CPU(memory);

  public:
    void loadProgram(string &fileName,
      int startAddr);

    void step();

    void runAll(int maxCycle);

    void reset();

    CPU &getCpu();

    Memory &getMemory();

    Screen &getScreen();
};
