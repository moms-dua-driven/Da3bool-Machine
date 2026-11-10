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

add_executable(Da3bool-Machine app/A2-S5-20250350-20250438-20250377-20250573.cpp
        include/ProgramLoader.h
        include/Memory.h
        include/Registers.h
        include/Instruction.h
        include/CPU.h
        include/ControlUnit.h
        include/ALU.h
        include/Screen.h
        include/Machine.h
        include/CLI.h
        include/MainWindow.h
        src/ALU.cpp
        src/CLI.cpp
        src/MainWindow.cpp
        src/Screen.cpp
        src/Memory.cpp
        src/Registers.cpp
        src/Instruction.cpp
        src/ProgramLoader.cpp
        src/CPU.cpp
        src/Machine.cpp
        src/ControlUnit.cpp)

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