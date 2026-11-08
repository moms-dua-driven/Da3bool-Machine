#pragma once
#include <cstdint>
#include <stdexcept>
#include "ALU.h"
#include "ControlUnit.h"
#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"
using namespace std;

class CPU {
  private:
    int pc;
    uint16_t ir;
    bool halted;
    Memory &memory;
    Registers registers;
    ControlUnit controlUnit;

  public:
    CPU(Memory &memory) : memory(memory) { reset(); }

    // Start address must be an even address from 00 to FE
    void startAt(int address) {
      if (address < 0 || address > 0xFE) throw out_of_range("Start address out of range");
      pc = address;
      halted = false;
    }

    uint16_t fetch() {
      if (pc < 0 || pc > 0xFE) throw out_of_range("Program counter out of memory range");
      const uint8_t first = memory.read(pc++);
      const uint8_t second = memory.read(pc++);
      return static_cast<uint16_t>((first << 8) | second);
    }

    Instruction decode(uint16_t raw) { return Instruction(raw); }

    void execute(const Instruction &instruction) {
      const int op = static_cast<int>(instruction.getOpcode());
      if (op >= 0x1 && op <= 0xA) {
        controlUnit.executeDataOp(instruction, registers, memory);
      } else if (op == 0xB || op == 0xC) {
        controlUnit.executeBranch(instruction, registers, pc, halted);
      } else {
        halted = true;
        throw invalid_argument("Invalid opcode");
      }
    }

    void runCycle() {
      if (halted) return;
      try {
        ir = fetch();
      } catch (...) {
        halted = true;
        throw;
      }
      Instruction instruction = decode(ir);
      execute(instruction);
    }

    void reset() {
      pc = 0;
      ir = 0;
      halted = false;
      registers.clear();
    }

    void halt() { halted = true; }
    bool isHalted() const { return halted; }
    int getPc() const { return pc; }
    uint16_t getIr() const { return ir; }
    Registers &getRegisters() { return registers; }
};
