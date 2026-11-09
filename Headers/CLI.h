#pragma once
#include "Machine.h"

class CLI {
private:
    Machine& machine;
public:
    CLI(Machine& m);
    void displayMenu();
    void handleChoice(int choice);
    void loadProgram();
    void overWriteValue();
    void stepThrogh();
    void runAll();
    void displayState();
    void displayMemoryMatrix();
    void displayError(string message);
    void run();
};