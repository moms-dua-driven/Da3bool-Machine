#pragma once
#include "ALU.h"

#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"

class ControlUnit {
  private:
  public:
    void executeDataOp(Instruction &inst,
      Registers &reg,
      Memory &mem);

    void executeDataBranch(Instruction &inst,
      Registers &reg,
      int &pc);
};
