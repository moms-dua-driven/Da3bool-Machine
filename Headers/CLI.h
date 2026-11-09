#pragma once
#include "Machine.h"
using namespace std;

class CLI {
  private:
    Machine &machine;

  public:
    CLI(Machine& machine) : machine(machine) {
    };

    static void displayMenu();

    void handleChoice(int choice);

    void loadProgram();

    void overWriteMemory();

    void overWriteRegister();

    void stepThrough();

    void runAll();

    void displayState();

    void displayMemoryMatrix();

    void run();

    static bool isValidMemoryAddress(int address);

    static bool isValidRegisterAddress(int address);
};
