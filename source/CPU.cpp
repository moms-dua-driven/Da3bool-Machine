#include "../Headers/CPU.h"

#include <stdexcept>

CPU::CPU(Memory &memory) : memory(memory) {
}

void CPU::startAt(const int address) {
  if (address < 0 || address >= 0xFF) throw out_of_range("Out of boundry");
  pc = address;
}

uint16_t CPU::fetch() {
  const uint8_t first = memory.read(pc++);
  const uint8_t second = memory.read(pc++);

  uint16_t result = first;
  result <<= 8;
  result |= second;

  return result;
}

Instruction CPU::decode(uint16_t raw) {
  Instruction instruction(raw);

  return instruction;
}

void CPU::execute(Instruction instruction) {
    controlUnit.executeDataOp(
        instruction,
        registers,
        memory
    );

    controlUnit.executeDataBranch(
        instruction,
        registers,
        pc
    );
}

void CPU::runCycle() {
  ir = fetch();
  const Instruction instruction()=decode(ir);
  execute(instruction);
}

void CPU::reset() {
  pc = 0x000;
  registers.clear();
  halted = false;
  ir = 0x000;
}

bool CPU::halted = false;

void CPU::halt() {
  halted = true;
}

bool &CPU::isHalted() {
  return halted;
}

int &CPU::getPc() {
  return pc;
}

uint16_t &CPU::getIr() {
  return ir;
}

Registers &CPU::getRegisters() {
  return registers;
}
