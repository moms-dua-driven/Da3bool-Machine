#pragma once
#include <iomanip>
#include <iostream>
#include <string>
#include "Machine.h"
using namespace std;


class CLI {
  private:
    Machine machine;

  public:
    void displayMenu();

    void handleChoice(int choice);

    void loadProgram();

    void overWriteMemory();

    void overWriteRegister();

    void stepThrogh();

    void runAll();

    void displayState();

    void displayMemoryMatrix();

    void displayError(string message);

    void run();

    bool isValidMemoryAddress(const int address);

    bool isValidRegisterAddress(const int address);
};
