#pragma once
#include <cstdlib>
#include <iomanip>
#include <iostream>
#include <string>
#include "Machine.h"
using namespace std;

class CLI {
  private:
    Machine &machine;

    string readLine() {
      string s;
      if (!getline(cin, s)) exit(0);   // end of input
      return s;
    }

    // Keeps asking until the user enters a hex number in [lo, hi]
    int readHex(const string &prompt, int lo, int hi) {
      while (true) {
        cout << prompt;
        string s = readLine();
        try {
          size_t used = 0;
          int v = stoi(s, &used, 16);
          if (used != s.size()) throw invalid_argument("extra characters");
          if (v >= lo && v <= hi) return v;
          cout << "Value out of range\n";
        } catch (...) {
          cout << "Please enter a valid HEX number\n";
        }
      }
    }

  public:
    CLI(Machine &m) : machine(m) {}

    void displayMenu() {
      cout << "\n==================== VOLE MACHINE ====================\n";
      cout << "1- Load a new program\n";
      cout << "---------------------------\n";
      cout << "| 2- Overwrite memory cell\n";
      cout << "| 3- Overwrite register\n";
      cout << "| 4- Run the program at once\n";
      cout << "| 5- Run the program step by step\n";
      cout << "| 6- Display the machine state\n";
      cout << "| 7- Reset the machine\n";
      cout << "---------------------------\n";
      cout << "8- Exit\n";
    }

    void handleChoice(int choice) {
      switch (choice) {
        case 1: loadProgram(); break;
        case 2: overwriteMemory(); break;
        case 3: overwriteRegister(); break;
        case 4: runAll(); break;
        case 5: stepThrough(); break;
        case 6: displayState(); break;
        case 7:
          machine.reset();
          cout << "Machine reset\n";
          break;
        case 8: exit(0);
        default: cout << "Please enter a correct number\n";
      }
    }

    void loadProgram() {
      cout << "Enter file's name\n";
      string fileName = readLine();
      int startAddr = readHex(
          "Enter start address [HEX, even number from 00 to FE]\n", 0, 0xFE);
      if (startAddr % 2 != 0) {
        cout << "Start address must be even\n";
        return;
      }
      try {
        int n = machine.loadProgram(fileName, startAddr);
        cout << n << " instruction(s) loaded successfully at address "
             << hex << uppercase << setw(2) << setfill('0') << startAddr << dec << "\n";
      } catch (const exception &e) {
        displayError(e.what());
      }
    }

    void overwriteMemory() {
      int address = readHex("Enter memory address [HEX 00-FF]\n", 0, 0xFF);
      int value = readHex("Enter the new value [HEX 00-FF]\n", 0, 0xFF);
      machine.getMemory().write(address, static_cast<uint8_t>(value));
      cout << "Memory cell updated successfully\n";
    }

    void overwriteRegister() {
      int index = readHex("Enter register index [HEX 0-F]\n", 0, 15);
      int value = readHex("Enter the new value [HEX 00-FF]\n", 0, 0xFF);
      machine.getCpu().getRegisters().write(index, static_cast<uint8_t>(value));
      cout << "Register updated successfully\n";
    }

    void stepThrough() {
      if (machine.getCpu().isHalted()) {
        cout << "The program has already halted (load a program or reset)\n";
        return;
      }
      cout << "-----Step by step execution has started-----\n";
      int count = 0;
      while (true) {
        try {
          machine.step();
        } catch (const exception &e) {
          displayError(e.what());
          break;
        }
        count++;
        cout << "----Step number: " << count << "----\n";
        displayState();

        if (machine.getCpu().isHalted()) {
          cout << "-----Program has ended-----\n";
          break;
        }
        cout << "Press enter for the next step or \"no\" to stop: ";
        string ch = readLine();
        if (ch == "no" || ch == "NO") break;
      }
    }

    void runAll() {
      try {
        machine.runAll(1000000);
      } catch (const exception &e) {
        displayError(e.what());
      }
      if (!machine.getCpu().isHalted())
        cout << "Stopped after 1,000,000 cycles (possible infinite loop)\n";
      cout << "-----Machine state-----\n";
      displayState();
    }

    void displayState() {
      CPU &cpu = machine.getCpu();
      cout << hex << uppercase << setfill('0');
      cout << "PC: " << setw(2) << cpu.getPc()
           << "   IR: " << setw(4) << cpu.getIr() << "\n";

      cout << "-----Registers-----\n";
      for (int i = 0; i < Registers::size(); i++)
        cout << "R" << i << "=" << setw(2) << (int)cpu.getRegisters().read(i)
             << ((i % 8 == 7) ? "\n" : "  ");

      cout << "-----Memory Matrix-----\n";
      displayMemoryMatrix();

      cout << dec << setfill(' ');
      cout << "-----Screen output-----\n";
      cout << machine.getScreen().getContent() << "\n";
    }

    void displayMemoryMatrix() {
      Memory &memory = machine.getMemory();
      cout << hex << uppercase << setfill('0');
      for (int i = 0; i < Memory::size(); i++) {
        cout << setw(2) << (int)memory.read(i) << " ";
        if ((i + 1) % 16 == 0) cout << "\n";
      }
      cout << dec << setfill(' ');
    }

    void displayError(const string &message) {
      cout << "Error: " << message << "\n";
    }

    void run() {
      while (true) {
        displayMenu();
        cout << "Enter your choice\n";
        string s = readLine();
        try {
          handleChoice(stoi(s));
        } catch (const invalid_argument &) {
          cout << "Please enter a correct number\n";
        } catch (const out_of_range &) {
          cout << "Please enter a correct number\n";
        }
      }
    }
};
