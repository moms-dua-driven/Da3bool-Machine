cmake_minimum_required(VERSION 3.10.0)
project(Da3bool-Machine VERSION 0.1.0 LANGUAGES C CXX)

add_executable(Da3bool-Machine Source/main.cpp
        Headers/Cpu.h
        Headers/ProgramLoader.h
        Headers/Instructions.h
        Headers/MemoryandScreen.h
        Headers/Registers.h)