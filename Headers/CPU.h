#pragma once
#include "ALU.h"
#include "ControlUnit.h"
#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"
#include <cstdint>

class CPU {
  private:
    int pc;
    uint16_t ir;
    bool halted;
    Memory &memory;
    Registers registers;
    ALU alu;
    ControlUnit controlUnit;

  public:
    CPU(Memory &memory) : memory(memory) {
    }

    void startAt(int address) {
      if (address < 0 || address >= 0xFF) throw out_of_range("Out of boundry");
      pc = address;
    }


    uint16_t fetch() {
      const uint8_t first = memory.read(pc++);
      const uint8_t second = memory.read(pc++);

      uint16_t result = first;
      result <<= 8;
      result |= second;

      return result;
    }

    Instruction decode(uint16_t raw) {
      return {raw};
    }

    void execute(Instruction instruction) {
      controlUnit.executeDataBranch(instruction, registers, pc);
    }

    void runCycle() {
      ir = fetch();
      const Instruction instruction(ir);
      execute(instruction);
    }


    void reset() {
      pc = 0x000;
      registers.clear();
      halted = false;
      ir = 0x000;
    }

    void halt() { halted = true; }
    bool &isHalted() { return halted; }
    int &getPc() { return pc; }
    uint16_t &getIr() { return ir; }
    Registers &getRegisters() { return registers; }
};
