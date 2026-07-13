# Getting Started

<cite>
**Referenced Files in This Document**
- [CMakeLists.txt](file://CMakeLists.txt)
- [main.cpp](file://main.cpp)
- [run.bat](file://run.bat)
- [.gitignore](file://.gitignore)
</cite>

## Table of Contents
1. [Introduction](#introduction)
2. [Project Structure](#project-structure)
3. [Environment Setup](#environment-setup)
4. [Installation and First-Time Configuration](#installation-and-first-time-configuration)
5. [Build and Run](#build-and-run)
6. [Automated Build Workflow](#automated-build-workflow)
7. [Verification](#verification)
8. [Troubleshooting Guide](#troubleshooting-guide)
9. [Conclusion](#conclusion)

## Introduction
QtSimpleDemo is a minimal Qt 6 application that demonstrates how to build and run a simple GUI app on Windows using CMake and MinGW. It provides an automated build script to configure, build, deploy with windeployqt, and launch the application.

## Project Structure
The project is intentionally small and focused:
- CMake configuration defines the Qt version, compiler standard, target components, and deployment steps.
- A single main source file creates a basic window.
- A Windows batch script automates environment setup, CMake configuration, building, deployment, and launching.
- A .gitignore excludes build artifacts and IDE-specific files.

```mermaid
graph TB
root["Repository Root"] --> cmake["CMakeLists.txt"]
root --> maincpp["main.cpp"]
root --> runbat["run.bat"]
root --> gitignore[".gitignore"]
cmake --> qtcore["Qt Core"]
cmake --> qtgui["Qt Gui"]
cmake --> qtwidgets["Qt Widgets"]
runbat --> cmake
runbat --> mingw["MinGW toolchain"]
runbat --> windeployqt["windeployqt"]
```

**Diagram sources**
- [CMakeLists.txt:1-63](file://CMakeLists.txt#L1-L63)
- [main.cpp:1-19](file://main.cpp#L1-L19)
- [run.bat:1-29](file://run.bat#L1-L29)
- [.gitignore:1-16](file://.gitignore#L1-L16)

**Section sources**
- [CMakeLists.txt:1-63](file://CMakeLists.txt#L1-L63)
- [main.cpp:1-19](file://main.cpp#L1-L19)
- [run.bat:1-29](file://run.bat#L1-L29)
- [.gitignore:1-16](file://.gitignore#L1-L16)

## Environment Setup
This project requires the following tools and paths:
- Qt 6 installed at E:/environment/frameworks/qt/6.11.1 (with a mingw_64 toolchain variant).
- CMake 3.16+ located at E:/environment/frameworks/qt/Tools/CMake_64/bin.
- MinGW-w64 compiler available under E:/environment/compilers/msys64/mingw64/bin.

Key requirements derived from the repository:
- CMake minimum version: 3.16
- C++ Standard: 17
- Qt Components: Core, Gui, Widgets
- Generator: MinGW Makefiles
- Deployment tool: windeployqt must be discoverable relative to the Qt installation used by CMake.

Notes:
- The CMake configuration expects Qt to be present under E:/environment/frameworks/qt/6.11.1 and will fail if not found.
- The batch script prepends MinGW and CMake binaries to PATH before invoking CMake.

**Section sources**
- [CMakeLists.txt:1-16](file://CMakeLists.txt#L1-L16)
- [CMakeLists.txt:22-24](file://CMakeLists.txt#L22-L24)
- [CMakeLists.txt:41-47](file://CMakeLists.txt#L41-L47)
- [run.bat:4-4](file://run.bat#L4-L4)

## Installation and First-Time Configuration
Follow these steps once to prepare your environment for this project:

1. Install Qt 6
   - Ensure Qt 6.11.1 is installed at E:/environment/frameworks/qt/6.11.1.
   - Verify that the mingw_64 toolchain variant exists under that directory.

2. Install CMake 3.16+
   - Place CMake at E:/environment/frameworks/qt/Tools/CMake_64/bin so it can be discovered by the provided script.

3. Install MinGW-w64
   - Ensure MinGW-w64 is installed at E:/environment/compilers/msys64/mingw64/bin.

4. Validate tool availability
   - Open a new Command Prompt and confirm that cmake, g++, and windeployqt are reachable via PATH or can be invoked using their full paths as configured by the script.

5. Optional: Configure your IDE
   - If you use an IDE, point it to the same Qt installation path and generator (MinGW Makefiles) to match the behavior of the provided script.

**Section sources**
- [CMakeLists.txt:9-16](file://CMakeLists.txt#L9-L16)
- [CMakeLists.txt:41-47](file://CMakeLists.txt#L41-L47)
- [run.bat:4-4](file://run.bat#L4-L4)

## Build and Run
Use the provided run.bat to automate the entire workflow:

1. Open a Command Prompt.
2. Navigate to the project root directory (where run.bat resides).
3. Execute:
   - run.bat

What happens:
- The script sets PATH to include MinGW and CMake.
- It creates a build directory if missing and configures the project using CMake with the MinGW Makefiles generator.
- It builds the project and runs a custom target that deploys dependencies with windeployqt and then launches the executable.

Output locations:
- The built executable is placed into the build/bin directory.
- windeployqt copies required Qt runtime DLLs next to the executable.

**Section sources**
- [run.bat:1-29](file://run.bat#L1-L29)
- [CMakeLists.txt:25-25](file://CMakeLists.txt#L25-L25)
- [CMakeLists.txt:49-57](file://CMakeLists.txt#L49-L57)

## Automated Build Workflow
The end-to-end process orchestrated by the script and CMake is shown below.

```mermaid
sequenceDiagram
participant User as "User"
participant Bat as "run.bat"
participant CMake as "CMake"
participant Ninja as "MinGW Makefiles"
participant Deploy as "windeployqt"
participant App as "MyQtApp.exe"
User->>Bat : Execute run.bat
Bat->>Bat : Set PATH (MinGW + CMake)
Bat->>CMake : Configure with "MinGW Makefiles"
CMake-->>Bat : Configure result
Bat->>Ninja : Build target "run"
Ninja->>Deploy : Invoke windeployqt on built exe
Deploy-->>Ninja : Copy Qt runtime DLLs
Ninja->>App : Launch MyQtApp.exe
App-->>User : Window appears
```

**Diagram sources**
- [run.bat:14-26](file://run.bat#L14-L26)
- [CMakeLists.txt:49-57](file://CMakeLists.txt#L49-L57)

## Verification
After running the script successfully:
- Confirm that build/bin contains MyQtApp.exe.
- Confirm that several Qt runtime DLLs are present alongside the executable (added by windeployqt).
- The application should open a window titled “Qt Simple Demo” sized approximately 800x600 pixels.

If the window does not appear:
- Check the console output for errors during configuration or build.
- Ensure windeployqt was found and executed successfully.
- Verify that the Qt installation path matches what CMake expects.

**Section sources**
- [CMakeLists.txt:25-25](file://CMakeLists.txt#L25-L25)
- [CMakeLists.txt:49-57](file://CMakeLists.txt#L49-L57)
- [main.cpp:9-11](file://main.cpp#L9-L11)

## Troubleshooting Guide
Common issues and resolutions:

- Qt not found under expected path
  - Symptom: CMake fails early indicating Qt cannot be found.
  - Resolution: Ensure Qt 6.11.1 is installed at E:/environment/frameworks/qt/6.11.1 and that the mingw_64 variant exists there.

- windeployqt not found
  - Symptom: CMake reports that windeployqt could not be found.
  - Resolution: Verify that windeployqt is available under the Qt installation’s bin directory and that CMake can locate it based on the Qt prefix path.

- MinGW or CMake not in PATH
  - Symptom: Errors about missing cmake or g++.
  - Resolution: The script adds MinGW and CMake to PATH; ensure those directories exist at the expected locations. If you run outside the script, add them manually.

- Generator mismatch
  - Symptom: CMake configuration fails due to incompatible generator.
  - Resolution: Use the MinGW Makefiles generator as configured by the script.

- Build artifacts cluttering the repository
  - Symptom: Generated files tracked in version control.
  - Resolution: The .gitignore excludes build/, cache, and compiled outputs. Keep generated files out of the repository.

- Rebuilding after changing Qt or compiler paths
  - Action: Delete the build directory and re-run run.bat to regenerate configuration.

**Section sources**
- [CMakeLists.txt:9-16](file://CMakeLists.txt#L9-L16)
- [CMakeLists.txt:41-47](file://CMakeLists.txt#L41-L47)
- [run.bat:4-4](file://run.bat#L4-L4)
- [.gitignore:1-16](file://.gitignore#L1-L16)

## Conclusion
You now have everything needed to set up, build, and run QtSimpleDemo on Windows. The provided script streamlines environment preparation, configuration, deployment, and execution. If you encounter issues, consult the troubleshooting section and verify that all tool paths match the repository expectations.