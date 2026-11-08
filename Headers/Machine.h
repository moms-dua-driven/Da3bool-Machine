#pragma once
#include <stdexcept>
#include <string>
#include <vector>
#include "CPU.h"
#include "Memory.h"
#include "ProgramLoader.h"
using namespace std;

class Machine {
  private:
    Memory memory;   // must be declared before cpu (cpu keeps a reference to it)
    CPU cpu;

  public:
    Machine() : memory(), cpu(memory) {}

    // Throws on any error; memory is untouched if the file is invalid.
    // Returns the number of instructions loaded.
    int loadProgram(const string &fileName, int startAddr) {
      if (startAddr < 0 || startAddr > 0xFE || startAddr % 2 != 0)
        throw invalid_argument("Start address must be an even number from 00 to FE");

      vector<uint16_t> program = ProgramLoader(fileName).parse();

      // Address FF is the screen, so the program must end before it
      if (startAddr + static_cast<int>(program.size()) * 2 > 0xFF)
        throw length_error("Program does not fit in memory at this start address");

      int addr = startAddr;
      for (uint16_t ins : program) {
        memory.write(addr, static_cast<uint8_t>(ins >> 8));
        memory.write(addr + 1, static_cast<uint8_t>(ins & 0xFF));
        addr += 2;
      }
      cpu.startAt(startAddr);
      return static_cast<int>(program.size());
    }

    void step() { cpu.runCycle(); }

    void runAll(int maxCycle) {
      for (int i = 0; i < maxCycle && !cpu.isHalted(); i++) step();
    }

    void reset() {
      memory.clear();
      cpu.reset();
    }

    CPU &getCpu() { return cpu; }
    Memory &getMemory() { return memory; }
    Screen &getScreen() { return memory.getScreen(); }
};
