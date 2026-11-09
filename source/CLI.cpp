#include "../Headers/CLI.h"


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
    case 5: stepThrogh();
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
    // while (!isValidMemoryAddress(startAddr) && (startAddr % 2 == 0 || startAddr == 0)) {
    // cout << "Please enter a correct address\n";
    // cin >> startAddr;
    // cin.ignore();
    // }
    machine.getCpu().startAt(pc);
    machine.loadProgram(fileName, startAddr);
}

void CLI::overWriteMemory() {
    cout << "Enter memory address\n";

    int address;
    uint8_t value;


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

    machine.getMemory().write(address, value);
    cout << "Memory cell updated successfully\n";
}

void CLI::overWriteRegister() {
    cout << "Enter register address\n";
    int address;
    uint8_t value;

    cin >> address;
    cin.ignore();

    while (!isValidRegisterAddress(address)) {
        cout << "Please enter a correct address\n";
        cin >> address;
    }
    cout << "Enter the new value\n";
    cin >> value;
    cin.ignore();
    machine.getCpu().getRegisters().write(address, value);
    cout << "Register cell updated successfully\n";
}


void CLI::stepThrogh() {
    cout << "-----Step by step execution has started-----\n";
    int count = 0;
    while (!machine.getCpu().isHalted()) {
        machine.step();
        count++;
        cout << " ----Step number: " << count << "----\n";

        cout << "Instruction to be executed : " << machine.getCpu().getIr() << endl;
        cout << "-----Machine state-----\n";

        displayState();
        cout << "Press enter to start the next step or \"no\" for end step by step excution: ";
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
    cout << "-----Memory Matrix-----\n";

    displayMemoryMatrix();
    cout << endl;
    cout << "-----Screen output-----\n";
    cout << machine.getScreen().getContent();
    cout << endl;
}

void CLI::displayMemoryMatrix() {
    Memory& memory = machine.getMemory();

    for (int i = 1; i <= 256; i++) {
        cout << hex << uppercase << setw(2) << setfill('0') << (int)memory.read(i - 1) << " ";

        if (i % 16 == 0) {
            cout << "\n";
        }
    }
}

void CLI::displayError(string message) {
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
