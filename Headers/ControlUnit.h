#pragma once
#include "ALU.h"
#include "CPU.h"
#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"

class ControlUnit {
 private:
 public:
  // لو هتغير اسم اي حاجه هنا غيرها عندي في Cpu class برضو. (محمد)
  void executeDataOp(Instruction& inst, Registers& reg, Memory& mem);

  void executeDataBranch(Instruction& inst, Registers& reg, int& pc);
};
