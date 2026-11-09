#pragma once
#include <string>
#include "CPU.h"            
#include "MemoryandScreen.h"

using namespace std;

class Machine {

private:

    CPU cpu;

    MemoryandScreen memory;

public:

    void loadProgram(string fileName, int startAddr);

    void step();

    void runAll(int maxCycle);

    void reset();
    
    CPU& getCpu();

    MemoryandScreen& getMemory();

    Screen& getScreen();

};