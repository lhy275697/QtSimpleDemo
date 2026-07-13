---
kind: logging_system
name: No logging system present
category: logging_system
scope:
    - '**'
source_files:
    - main.cpp
---

This repository is a minimal Qt Widgets demo that creates an empty window and does not include any logging framework, log-level management, structured logging, or dedicated logger initialization. The only source file `main.cpp` uses bare Qt application setup with no calls to any logging library (e.g., spdlog, QLoggingCategory, Boost.Log) and no custom logging infrastructure. There are no `log/`, `logging/`, or similar directories, and grep finds zero references to log/logg/logger patterns anywhere in the codebase.