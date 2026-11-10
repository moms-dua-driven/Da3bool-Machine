#include "../include/CLI.h"

#include <iomanip>


void CLI::displayMenu() {
  cout << "Enter the operation's number you want\n";
  cout << "1- load a new program\n\n";
  cout << "If you only loaded a program before\n";
  cout << "---------------------------\n";
  cout << "| 2- Overwrite memory cell\n";
  cout << "| 3- Overwrite register cell\n";
  cout << "| 4- Run the program at once\n";
  cout << "| 5- Run the program step by step\n";
  cout << "| 6- Display the machine state\n";
  cout << "| 7- Reset the machine\n";
  cout << "--------------------------\n\n";
  cout << "8- Exit\n";
}


void CLI::handleChoice(int choice) {
  switch (choice) {
    case 1: loadProgram();
      break;

    case 2: overWriteMemory();
      break;
    case 3: overWriteRegister();
      break;
    case 4: runAll();
      break;
    case 5: stepThrough();
      break;
    case 6: displayState();
      break;
    case 7: machine.reset();
      break;
    case 8: exit(0);
    default: cout << "Invalid choice\n";
  }
}

void CLI::loadProgram() {
  string fileName;
  cout << "Enter file's name\n";
  getline(cin, fileName);


  cout << "Enter start address\n ";
  int startAddr;
  cin >> startAddr;
  cin.ignore();

  cout << "Enter program counter\n";
  int pc;
  cin >> pc;
  cin.ignore();
  machine.loadProgram(fileName, startAddr);
  machine.getCpu().startAt(pc);
  cout << "Program loaded successfully\n";
}

void CLI::overWriteMemory() {
  cout << "Enter memory address\n";

  int address;
  int value;


  cin >> address;
  cin.ignore();

  while (!isValidMemoryAddress(address)) {
    cout << "Please enter a correct address\n";
    cin >> address;
    cin.ignore();
  }


  cout << "Enter the new value\n";
  cin >> value;
  cin.ignore();

  if (value < 0 || value > 0xFF) {
    cout << "Please enter a value between 0 and 255\n";
    return;
  }

  machine.getMemory().write(address, static_cast<uint8_t>(value));
  cout << "Memory cell updated successfully\n";
}

void CLI::overWriteRegister() {
  cout << "Enter register address\n";
  int address;
  int value;

  cin >> address;
  cin.ignore();

  while (!isValidRegisterAddress(address)) {
    cout << "Please enter a correct address\n";
    cin >> address;
  }
  cout << "Enter the new value\n";
  cin >> value;
  cin.ignore();
  if (value < 0 || value > 0xFF) {
    cout << "Please enter a value between 0 and 255\n";
    return;
  }

  machine.getCpu().getRegisters().write(address, static_cast<uint8_t>(value));
  cout << "Register cell updated successfully\n";
}


void CLI::stepThrough() {
  cout << "-----Step by step execution has started-----\n";
  int count = 0;
  while (!CPU::isHalted()) {
    machine.step();
    count++;
    cout << " ----Step number: " << count << "----\n";

    cout << "Instruction to be executed: "
         << hex << uppercase << setw(4) << setfill('0')
         << machine.getCpu().getIr() << dec << setfill(' ') << endl;
    cout << "-----Machine state-----\n";

    displayState();
    cout << "Press enter to start the next step or \"no\" for end step by step execution: ";
    string ch;
    getline(cin, ch);

    if (ch == "no" || ch == "NO" || ch == "No" || ch == "nO") {
      break;
    }
  }
}


void CLI::runAll() {
  machine.runAll(1000000);
  cout << "-----Machine state-----\n";
  displayState();
}

void CLI::displayState() {
  cout << "-----CPU state-----\n";
  cout << "PC: " << hex << uppercase << setw(4) << setfill('0')
       << machine.getCpu().getPc()
       << "  IR: " << setw(4) << machine.getCpu().getIr()
       << dec << setfill(' ') << "\n";
  cout << "-----Memory Matrix-----\n";

  displayMemoryMatrix();
  cout << endl;
  cout << "-----Screen output-----\n";
  cout << machine.getScreen().getContent();
  cout << endl;
}

void CLI::displayMemoryMatrix() {
  Memory &memory = machine.getMemory();

  for (int i = 1; i <= 256; i++) {
    cout << hex << uppercase << setw(2) << setfill('0') << static_cast<int>(memory.read(i - 1)) << " ";

    if (i % 16 == 0) {
      cout << "\n";
    }
  }
  cout << dec << setfill(' ');
}

void CLI::run() {
  int choice;
  while (true) {
    displayMenu();
    cout << "Enter your choice\n";
    cin >> choice;
    cin.ignore();
    while (choice < 1 || choice > 8) {
      cout << "Please enter a valid choice\n";
      cin >> choice;
      cin.ignore();
    }

    handleChoice(choice);
  }
}

bool CLI::isValidMemoryAddress(const int address) {
  if (address < 0 || address >= 256) throw out_of_range("Out of boundry");
  return true;
}

bool CLI::isValidRegisterAddress(const int address) {
  if (address < 0 || address >= 16) throw out_of_range("Out of boundry");
  return true;
}
