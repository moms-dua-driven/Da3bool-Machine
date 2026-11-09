#include "../Headers/Machine.h"
#include "../Headers/ProgramLoader.h"

Machine::Machine() : memory(), cpu(memory) {
}

void Machine::loadProgram(string &fileName,
  int startAddr) {
  vector<uint16_t> p = ProgramLoader().parse(fileName);
  if (startAddr < 0 || startAddr > 0xFE ||
    startAddr + static_cast<int>(p.size()) * 2 > 0xFF) {
    throw out_of_range("Program does not fit in memory");
  }

  for (uint16_t i: p) {
    uint8_t first = (i >> 8) & 0xFF;
    uint8_t second = i & 0xFF;
    memory.write(startAddr++, first);
    memory.write(startAddr++, second);
  }
}

void Machine::step() {
  cpu.runCycle();
}

void Machine::runAll(int maxCycle) {
  for (int i = 0; i < maxCycle && !cpu.isHalted(); i++) {
    step();
  }
}

void Machine::reset() {
  memory.clear();
  cpu.reset();
}

CPU &Machine::getCpu() {
  return cpu;
}

Memory &Machine::getMemory() {
  return memory;
}

Screen &Machine::getScreen() {
  return memory.getScreen();
}
