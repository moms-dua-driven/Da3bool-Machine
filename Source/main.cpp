#include "../Headers/All.h"
#include "../Headers/Instruction.h"

#include <iostream>

int main() {
  ProgramLoader pl("C://Users//pc//Da3bool-Machine//Source//test.txt");
  vector<uint16_t> p = pl.parse();

  for (uint16_t i : p) {
    cout << hex << i << endl;
  }

  Instruction ins(p[0]);
  cout << (int)ins.getOpcode() << endl;
  cout << (int)ins.getR() << endl;
  cout << (int)ins.getS() << endl;
  cout << (int)ins.getT() << endl;
  cout << (int)ins.getXY() << endl;
}