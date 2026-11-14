#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include "MemoryandScreen.h"
#include "Registers.h"
#include "CPU.h"
using namespace std;
class Machine {

private:


	CPU cpu;

	MemoryandScreen memory;




public:

	

	void loadProgram(string fileName, int startAddr) {

		

		ifstream programFile(fileName);

		if (!programFile.is_open()) {

			cout << "couldn't open the file please enter a correct path\n" << fileName << endl;

			return;
		}

		string instruction;

		int startAddr2 = startAddr;

		while(getline(programFile,instruction)) {

			

			if (instruction.empty()) {

				continue;

			}

			if (instruction[0] == ';') {

				continue;

			}

			try {

				


				string hexPart = instruction.substr(0, 4);

				int instruct_int = stoi(hexPart, nullptr, 16);

				uint8_t instructionHal1 = (instruct_int >> 8) & 0xFF;

				uint8_t instructionHal2 = instruct_int & 0xFF;

				
				memory.write(startAddr2, instructionHal1);

				memory.write(startAddr2 + 1, instructionHal2);

				startAddr2 += 2;


				
				 
				 
				


			}
			catch (const exception& e) {

				cout << "Error: Invalid Hex number in the file please load another file\n" << endl;

				memory.clear();

				return;
				
			}

			

		}
		
		programFile.close();

		cout << "Program loaded successfuly at address" << hex << startAddr << "\n";

	}

	void step() {

		cpu.runCycle();

	}

	void runAll(int maxCycle) {

		for (int i = 0; i < maxCycle && !cpu.isHalted(); i++) {

			step();

		}

	}

	void reset() {

		memory.clear();
		
		

		cpu.reset();
	}

	CPU& getCpu() {

		return cpu;

	}

	MemoryandScreen& getMemory() {

		return memory;

	}

	Screen& getScreen() {

		return memory.getScreen();

	}



};
