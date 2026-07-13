---
kind: dependency_management
name: CMake + Hardcoded Qt Path (No Package Manager)
category: dependency_management
scope:
    - '**'
source_files:
    - CMakeLists.txt
---

This repository does not use a conventional dependency-management system. There are no package manifests (e.g. `go.mod`, `package.json`, `vcpkg.json`, `conanfile.txt`) and no vendoring directory. The only third-party dependency is the Qt framework, which is resolved entirely through CMake with a hard-coded absolute path on the developer's machine.

Key mechanics in `CMakeLists.txt`:
- `set(QT_BASE_DIR "E:/environment/frameworks/qt/6.11.1")` pins Qt to an absolute local installation; if that path does not exist the build fails immediately via `message(FATAL_ERROR ...)`.
- `CMAKE_PREFIX_PATH` is set to `${QT_BASE_DIR}/mingw_64` so CMake's `find_package(Qt6 REQUIRED COMPONENTS Core Gui Widgets)` locates the toolchain-config files for the MinGW 64-bit build of Qt.
- `windeployqt` is located via `find_program(... HINTS "${Qt${QT_VERSION_MAJOR}_DIR}/../../../bin" NO_DEFAULT_PATH)` and invoked as part of a custom `run` target to bundle runtime DLLs alongside the executable.
- No lockfile or version pinning exists outside this single string literal; updating Qt requires editing the path manually.

Consequences:
- Not portable across machines — every developer must mirror the same absolute layout under `E:/environment/frameworks/qt/6.11.1`.
- No automated upgrade or audit workflow (no `vcpkg install`, `conan update`, etc.).
- Dependency graph is trivially small (Core, Gui, Widgets) and fully declared via `target_link_libraries`.