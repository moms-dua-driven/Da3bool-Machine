<<<<<<< HEAD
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
=======
#include "./MemoryandScreen.h"
#include "./Registers.h"
// #include "./Instruction.h"

class ControlUnit {
  public:
  void executeDataOp (Instruction inst, Registers regs, MemoryandScreen mem){

  }
  int executeBranch (Instruction inst, Registers regs, int pc){
    
  }
};
>>>>>>> cfbb54e (add ALU and ControlUnit headers)
