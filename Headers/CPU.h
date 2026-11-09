#pragma once
#include "ALU.h"
#include "ControlUnit.h"
#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"
#include <cstdint>
#include <iostream>

class CPU {
  private:
    int pc = 0;
    uint16_t ir = 0x0000;
    static bool halted;
    Memory &memory;
    Registers registers;
    ALU alu;
    ControlUnit controlUnit;

  public:
    CPU(Memory &memory);

    void startAt(const int address);

    uint16_t fetch();

    Instruction decode(uint16_t raw);

    void execute(Instruction instruction);

    void runCycle();

    void reset();

    void halt();

    static bool &isHalted();

    int &getPc();

    void setMemory(Memory &memory);

    uint16_t &getIr();

    Registers &getRegisters();
};
