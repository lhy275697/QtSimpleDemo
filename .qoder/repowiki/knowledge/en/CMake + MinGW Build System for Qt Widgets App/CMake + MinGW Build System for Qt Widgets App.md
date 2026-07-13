---
kind: build_system
name: CMake + MinGW Build System for Qt Widgets App
category: build_system
scope:
    - '**'
source_files:
    - CMakeLists.txt
    - run.bat
---

This repository uses CMake as its build system to compile a minimal Qt Widgets application (single main.cpp) with the MinGW toolchain on Windows. The build is configured for an out-of-source tree under build/, and a convenience batch script automates configuration, compilation, deployment via windeployqt, and execution.

Build toolchain and environment
- Generator: MinGW Makefiles (invoked by run.bat).
- Compiler: MinGW-w64 from MSYS2 (E:/environment/compilers/msys64/mingw64/bin).
- C++ standard: C++17 (CMAKE_CXX_STANDARD 17, required).
- Qt version: auto-detected between Qt5/Qt6; the project expects a local Qt 6.11.1 installation at E:/environment/frameworks/qt/6.11.1/mingw_64.

CMake configuration highlights
- CMAKE_PREFIX_PATH is set to the detected Qt install so find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets) resolves automatically.
- Qt meta-object code generation is enabled (AUTOMOC, AUTORCC, AUTOUIC).
- Sources are collected recursively from the source root via GLOB_RECURSE *.cpp/*.h, then filtered to exclude anything under the binary directory.
- Output binaries go to ${CMAKE_BINARY_DIR}/bin.
- A custom target run chains three steps: invoke windeployqt against the built .exe, then launch it directly — this is the primary developer entry point.

Developer workflow
The single entry point is run.bat:
1. Prepends MSYS2 MinGW and CMake paths to PATH.
2. Creates and enters build/.
3. Runs cmake -G "MinGW Makefiles" ..
4. Builds and runs via cmake --build . --target run, which deploys Qt runtime DLLs and starts the app.

No CI, Dockerfile, packaging scripts, or cross-compilation targets exist in this repository; the setup is intended for local Windows development only.