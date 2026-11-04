class CLI {

private:

	Machine& machine;

public:

	

	CLI(Machine& m) : machine(m) {};

	void displayMenu() {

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

		cout << "8- Exit";

		

	}

	int handleChoice(int choice) {

		while (true) {

			

				

			if (choice == 1) {

				loadProgram();

				break;

			}
			else if (choice == 2) {

				overWriteValue();

				break;

			}
			else if (choice == 3) {

				overWriteValue();

				break;

			}
			else if (choice == 4) {

				runAll();

				break;

			}
			else if (choice == 5) {

				stepThrogh();
				

				break;

			}
			else if (choice == 6) {

				displayState();



				break;

			}
			else if (choice == 7) {


				machine.reset();

				

				break;

			}
			else if (choice == 8) {

				exit(0);


			}
			else {

				cout << "Please enter a correct number\n";

				cin >> choice;

				cin.ignore();

				continue;

			}

			

		}

		

		
		
	}
	

	void loadProgram() {

		string fileName;

		cout << "Enter file's name\n";
		
		cin.ignore();

		getline(cin, fileName);

		while (true) {

			cout << "Enter start address\n THE ADDRESS MUST BE HEXADECIEMAL EVEN NUMBER FROM 00 TO FF\n";

			int dec = 0;

			string startAddr_STR;

			cin >> startAddr_STR;

			cin.ignore();

			int startAddr;

			try {
				startAddr = stoi(startAddr_STR, nullptr, 16);
			}
			catch (const exception& e) {

				cout << "Error: Invalid Hex number" << endl;

				continue;
			}

			if (startAddr >= 256 || startAddr % 2 != 0) {

				cout << "Please Enter a valid number";

				continue;

			}

			machine.loadProgram(fileName, startAddr);

			break;


		}


			//ProgramLoader(fileName);
		

	}

	void overWriteValue() {

		cout << "Enter 1 for overwrite memory or enter 2 for overwrite register\n";

		int type;

		cin >> type;

		cin.ignore();

		string addr, stringNum;

		int address ,value;

		if (type == 1) {

			while (true) {

				cout << "Enter memory address [HEX]\n";

				cin >> addr;

				cin.ignore();

				try {
					address = stoi(addr, nullptr, 16);

					if (address >= 0 && address <= 255)
					{
						break;
					}

					cout << "Please enter a correct address\n";
				}
				catch (...) { 
					cout << "Please enter a valid HEX number\n"; 

					continue;
				}


			}

			while (true) {

				cout << "Enter the new value\n";

				cin >> stringNum;

				cin.ignore();

				try {
					value = stoi(stringNum, nullptr, 16);

					if (value >= 0 && value <= 255)
					{
						break;
					}

					cout << "Please enter a correct value\n";
				}
				catch (...) {
					cout << "Please enter a valid HEX number\n";

					continue;
				}


			}

			machine.getMemory().write(address, (uint8_t)value);
			cout << "Memory cell updated successfully\n";

		}
		else if (type == 2) {

			while (true) {

				cout << "Enter register index\n";

				cin >> addr;

				cin.ignore();

				try {
					address = stoi(addr, nullptr, 16);

					if (address >= 0 && address <= 15)
					{
						break;
					}

					cout << "Please enter a correct address\n";
				}
				catch (...) {
					cout << "Please enter a valid HEX number\n";

					continue;
				}

			}

			while (true) {

				cout << "Enter new value[HEX]\n";

				cin >> stringNum;

				cin.ignore();

				try {
					value = stoi(stringNum, nullptr, 16);

					if (value >= 0 && value <= 255)
					{
						break;
					}

					cout << "Please enter a correct value\n";
				}
				catch (...) {
					cout << "Please enter a valid HEX number\n";

					continue;
				}

			}

			machine.getCpu().getRegisters().write(address, (uint8_t)value);

			cout << "Register updated successfully!\n";

		}
		else {
			cout << "Invalid choice\n";
		}


	}

	void stepThrogh() {

		cout << "-----Step by step excution has started-----\n";

		int count = 0;

		while (true) {

			machine.step();

			count++;

			cout << " ----Step number: " << count << "----\n";

			

			

			displayState();

			cout << "Press enter to start the next step or \"no\" for end step by step excution: ";

			string ch;

			getline(cin, ch);

			if (ch == "no" || ch == "NO") {

				break;

			}

			if (machine.getCpu().isHalted()) {

				cout << "-----Program has ended-----\n";

				break;

			}

			


		}


	}

	void runAll() {

		machine.runAll(1000000);

		cout << "-----Machine state-----\n";

		CLI::displayState();

	}

	void displayState() {

		cout << "-----Memory Matrix-----\n";

		CLI::displayMemoryMatrix();

		cout << endl;

		cout << "-----Screen output-----\n";

		cout << machine.getScreen().getContent();

		cout << endl;


	}

	void displayMemoryMatrix() {

		Memory& memory = machine.getMemory();

		for (int i = 1; i <= 256; i++) {

			cout << hex << uppercase << setw(2) << setfill('0') << (int)memory.read(i - 1) << " ";

			if (i % 16 == 0) {

				cout << "\n";

			}

			

		}

	}

	void displayError(string message) {



	}

	void run() {


		int choice;

		while (true) {

			displayMenu();

			cout << "Enter your choice\n";

			cin >> choice;

			cin.ignore();

			handleChoice(choice);


		}

		

		


	}




};