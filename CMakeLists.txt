cmake_minimum_required(VERSION 3.10.0)
project(Da3bool-Machine VERSION 0.1.0 LANGUAGES C CXX)

add_executable(Da3bool-Machine source/main.cpp
        Headers/ProgramLoader.h
        Headers/Memory.h
        Headers/Registers.h
        Headers/Instruction.h
        Headers/Cpu.h
        Headers/ControlUnit.h
        Headers/Alu.h
        Headers/Screen.h
        Headers/Machine.h
        Headers/CLI.h
        source/ALU.cpp
        source/CLI.cpp
        source/Screen.cpp
        source/Memory.cpp
        source/Registers.cpp
        source/Instruction.cpp
        source/ProgramLoader.cpp
        source/CPU.cpp
        source/Machine.cpp
        source/ControlUnit.cpp
        source/CLI.cpp)

target_compile_features(Da3bool-Machine PRIVATE cxx_std_23)

set_target_properties(Da3bool-Machine PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
)