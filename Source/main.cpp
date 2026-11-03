#include "../Headers/All.h"
#include "../Headers/Instruction.h"

#include <iostream>

int main() {
  vector<uint16_t> p = ProgramLoader("C://Users//pc//Da3bool-Machine//Source//test.txt").parse();

  for (uint16_t i: p) {
    cout << hex << uppercase << i << endl;
  }

  Instruction ins(p[0]);
  cout << (int) ins.getOpcode() << endl;
  cout << (int) ins.getR() << endl;
  cout << (int) ins.getS() << endl;
  cout << (int) ins.getT() << endl;
  cout << (int) ins.getXY() << endl;
}
