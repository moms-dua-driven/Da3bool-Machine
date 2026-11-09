#include "../Headers/ControlUnit.h"

void ControlUnit::executeDataOp(Instruction& inst, Registers& reg,
                                Memory& mem) {
  switch (inst.getOpcode()) {
    case Opcode::LOAD_MEM:
      reg.write(inst.getR(), mem.read(inst.getXY()));
      break;

    case Opcode::LOAD_IMM:
      reg.write(inst.getR(), inst.getXY());
      break;

    case Opcode::STORE:
      mem.write(inst.getXY(), reg.read(inst.getR()));
      break;

    case Opcode::MOVE:
      reg.write(inst.getT(), reg.read(inst.getS()));
      break;

    case Opcode::ADD_INT:
      reg.write(inst.getR(),
                ALU::addInt(reg.read(inst.getS()), reg.read(inst.getT())));
      break;

    case Opcode::ADD_FLOAT:
      reg.write(inst.getR(),
                ALU::addFloat(reg.read(inst.getS()), reg.read(inst.getT())));
      break;

    case Opcode::OR:
      reg.write(inst.getR(),
                ALU::bitOr(reg.read(inst.getS()), reg.read(inst.getT())));
      break;

    case Opcode::AND:
      reg.write(inst.getR(),
                ALU::bitAnd(reg.read(inst.getS()), reg.read(inst.getT())));
      break;

    case Opcode::XOR:
      reg.write(inst.getR(),
                ALU::bitXor(reg.read(inst.getS()), reg.read(inst.getT())));
      break;

    case Opcode::ROTATE:
      reg.write(inst.getR(),
                ALU::rotateRight(reg.read(inst.getR()), inst.getT()));
      break;

    case Opcode::HALT:
      CPU::isHalted() = true;
      break;
  }
}

void ControlUnit::executeDataBranch(Instruction& inst, Registers& reg, int& pc) {
  if (inst.getOpcode() == Opcode::JUMP_EQ &&
      reg.read(0) == reg.read(inst.getR()))
    pc = inst.getXY();
}