cmake_minimum_required(VERSION 3.10.0)
project(Da3bool-Machine VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

find_package(Qt6 COMPONENTS Widgets QUIET)
if (NOT Qt6_FOUND)
    find_package(Qt5 COMPONENTS Widgets REQUIRED)
    set(QT_PACKAGE Qt5)
else()
    set(QT_PACKAGE Qt6)
endif()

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
        Headers/MainWindow.h
        source/ALU.cpp
        source/CLI.cpp
        source/MainWindow.cpp
        source/Screen.cpp
        source/Memory.cpp
        source/Registers.cpp
        source/Instruction.cpp
        source/ProgramLoader.cpp
        source/CPU.cpp
        source/Machine.cpp
        source/ControlUnit.cpp
        source/CLI.cpp)

target_link_libraries(Da3bool-Machine PRIVATE ${QT_PACKAGE}::Widgets)

target_compile_features(Da3bool-Machine PRIVATE cxx_std_23)

set_target_properties(Da3bool-Machine PROPERTIES
        CXX_STANDARD 23
        CXX_STANDARD_REQUIRED ON
        CXX_EXTENSIONS OFF
)

if (WIN32)
    find_program(WINDEPLOYQT_EXECUTABLE
            NAMES windeployqt windeployqt6
            HINTS "${CMAKE_PREFIX_PATH}/bin")
    if (WINDEPLOYQT_EXECUTABLE)
        add_custom_command(TARGET Da3bool-Machine POST_BUILD
                COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                        --no-translations
                        "$<TARGET_FILE:Da3bool-Machine>"
                COMMENT "Deploying Qt runtime libraries")
    endif()
endif()