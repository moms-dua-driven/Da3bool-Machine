# Da3bool Machine — A Vole-Machine-Emulator

## 1. What This Program Is

Da3bool Machine is a desktop emulator for the Vole machine instruction set.
It provides a Qt-based graphical interface for loading and executing programs
while inspecting the machine state in real time.

The interface includes:

- CPU program counter and instruction register
- A complete 256-byte memory view
- All 16 CPU registers
- Screen output
- Single-step and full-program execution
- Direct instruction entry
- Editable memory and register values
- Current-instruction highlighting during step-by-step execution

## 2. Project Layout

```text
Da3bool-Machine/
├── CMakeLists.txt          Build configuration
├── README.md               This documentation
├── Headers/                C++ header files
│   ├── CPU.h               CPU state and execution
│   ├── Machine.h           Complete machine facade
│   ├── Memory.h            256-byte memory
│   ├── Registers.h         CPU registers
│   ├── Screen.h            Screen output device
│   └── MainWindow.h        Qt GUI window
├── source/                 C++ implementation files
│   ├── main.cpp            Qt application entry point
│   ├── MainWindow.cpp      GUI implementation
│   ├── CPU.cpp             CPU implementation
│   ├── Machine.cpp         Machine implementation
│   ├── Memory.cpp          Memory implementation
│   └── ProgramLoader.cpp   Program file parser
└── source/test.txt         Example program
```

## 3. What You Need to Install

### Windows

- CMake 3.10 or newer
- A C++23 compiler, such as MinGW or Visual Studio
- Qt 6 with the Widgets component
- Ninja, or another CMake-supported build generator

The Qt compiler must match the compiler used to build the project. For
example, a MinGW Qt installation may be located at:

```text
E:\Qt\6.12.0\mingw_64
```

### Linux

On Ubuntu or another Debian-based distribution, install the build tools and
Qt development packages:

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build qt6-base-dev
```

If Qt 6 is unavailable on your distribution, Qt 5 Widgets can be used
instead:

```bash
sudo apt install qtbase5-dev
```

## 4. How to Build and Run

### Windows PowerShell

Open PowerShell in the repository directory. Replace the Qt path with the
location of Qt on your machine:

```powershell
cmake -S . -B build -G Ninja `
  -DCMAKE_PREFIX_PATH=E:/Qt/6.12.0/mingw_64
cmake --build build --parallel
.\build\Da3bool-Machine.exe
```

The Windows build automatically runs `windeployqt` when it is available,
copying the required Qt DLLs and platform plugins beside the executable.

### Linux

Open a terminal in the repository directory:

```bash
cmake -S . -B build -G Ninja
cmake --build build --parallel
./build/Da3bool-Machine
```

If Qt is installed in a custom location, provide it through
`CMAKE_PREFIX_PATH`:

```bash
cmake -S . -B build -G Ninja \
  -DCMAKE_PREFIX_PATH=/path/to/Qt/6.x.x/gcc_64
cmake --build build --parallel
./build/Da3bool-Machine
```

For an already configured build directory, use:

```bash
cmake --build build --parallel
```

## 5. How to Use the Program

### Loading a Program File

1. Click **Browse** and select a program file.
2. Set **Load at** to the memory address where the program should be stored.
3. Set **Program counter** to the address of the first instruction.
4. Click **Load program**.
5. Click **Step** to execute one instruction or **Run** to execute until halt.

### Typing Instructions Directly

1. Set the **Load at** and **Program counter** addresses.
2. Click **Type instructions**.
3. Enter one instruction per line, or separate instructions with spaces.
4. Click **Load instructions**.

Example:

```text
2005
2103
5201
30FF
C000
```

The memory grid and register values can be edited directly by double-clicking
their cells. Click **Reset** to clear memory, registers, screen output, and
CPU state.

### Program File Format

Each instruction must be on its own line and contain exactly four hexadecimal
characters. For example:

```text
2003
2100
2201
C000
```

Instructions must be in the range `1000` through `C000`. Empty lines are
ignored. The `C000` instruction halts execution.

When using step-by-step execution, press **Step** to execute the next
instruction. The current two-byte instruction is highlighted in the memory
view.

## 6. Big Thanks To

- Dr. Moahmed El-Ramly
- Eng. Esraa Salem
