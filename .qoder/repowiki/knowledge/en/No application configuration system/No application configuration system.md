---
kind: configuration_system
name: No application configuration system
category: configuration_system
scope:
    - '**'
source_files:
    - CMakeLists.txt
    - main.cpp
---

This repository is a minimal Qt Widgets demo that contains no runtime configuration system. The single source file `main.cpp` hard-codes the window title and size, and there are no config files (`.yaml`, `.toml`, `.env`, `.ini`, `.properties`, JSON), no config-loading code, no feature flags, and no environment-variable handling anywhere in the project. The only build-time settings live in `CMakeLists.txt` (Qt install path, C++ standard, output directory) and `run.bat`, which are purely build/deploy concerns rather than application configuration.