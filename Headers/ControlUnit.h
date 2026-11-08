#pragma once
#include <stdexcept>
#include "ALU.h"
#include "Instruction.h"
#include "Memory.h"
#include "Registers.h"

class ControlUnit {
  private:
    ALU alu;

  public:
    // Opcodes 1..A : data movement, arithmetic/logic, rotate
    void executeDataOp(const Instruction &ins, Registers &regs, Memory &mem) {
      const int r = ins.getR(), s = ins.getS(), t = ins.getT(), xy = ins.getXY();

      switch (ins.getOpcode()) {
        case Opcode::LOAD_MEM:  regs.write(r, mem.read(xy)); break;
        case Opcode::LOAD_IMM:  regs.write(r, static_cast<uint8_t>(xy)); break;
        case Opcode::STORE:     mem.write(xy, regs.read(r)); break;
        case Opcode::MOVE:      regs.write(t, regs.read(s)); break; // 40RS : R -> S
        case Opcode::ADD_INT:   regs.write(r, alu.addInt(regs.read(s), regs.read(t))); break;
        case Opcode::ADD_FLOAT: regs.write(r, alu.addFloat(regs.read(s), regs.read(t))); break;
        case Opcode::OR:        regs.write(r, alu.bitOr(regs.read(s), regs.read(t))); break;
        case Opcode::AND:       regs.write(r, alu.bitAnd(regs.read(s), regs.read(t))); break;
        case Opcode::XOR:       regs.write(r, alu.bitXor(regs.read(s), regs.read(t))); break;
        case Opcode::ROTATE:    regs.write(r, alu.rotateRight(regs.read(r), t)); break;
        default: throw std::invalid_argument("Not a data operation");
      }
    }

    // Opcodes B and C : jump and halt
    void executeBranch(const Instruction &ins, Registers &regs, int &pc, bool &halted) {
      switch (ins.getOpcode()) {
        case Opcode::JUMP_EQ:
          if (regs.read(ins.getR()) == regs.read(0)) pc = ins.getXY();
          break;
        case Opcode::HALT:
          halted = true;
          break;
        default: throw std::invalid_argument("Not a branch operation");
      }
    }
};
