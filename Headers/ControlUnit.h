#pragma once
#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"

class ControlUnit {
  private:


  public:
    // لو هتغير اسم اي حاجه هنا غيرها عندي في Cpu class برضو. (محمد)
    void executeDataOp(Instruction &instruction,
      Registers &registers,
      Memory &memory);

    void executeDataBranch(Instruction &instruction,
      Registers &registers,
      int &pc);
};
