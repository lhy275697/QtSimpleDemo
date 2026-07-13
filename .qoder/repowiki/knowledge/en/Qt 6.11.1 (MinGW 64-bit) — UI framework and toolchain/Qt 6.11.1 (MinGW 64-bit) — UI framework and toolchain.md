---
kind: external_dependency
name: Qt 6.11.1 (MinGW 64-bit) — UI framework and toolchain
slug: qt
category: external_dependency
category_hints:
    - vendor_identity
    - client_constraint
scope:
    - '**'
---

### Identity
- Components used: Core, Gui, Widgets (no QML/Quick).

### Role in this repo
- The only runtime dependency; `main.cpp` creates a bare `QWidget` window via `QApplication`.
- A custom `run` target calls `windeployqt` on the built `.exe` before launching it, ensuring all Qt DLLs are copied next to the binary.

### Integration points
- `CMakeLists.txt:9-16` — hard-coded `QT_BASE_DIR`; if that path does not exist the configure step fails immediately.
- `CMakeLists.txt:41-47` — `windeployqt` is located relative to the Qt prefix (`${Qt${QT_VERSION_MAJOR}_DIR}/../../../bin`).
- `run.bat` prepends MSYS2 mingw64 + CMake paths and invokes `cmake -G "MinGW Makefiles" ..` then `cmake --build . --target run`.

### Stable constraints / gotchas
- Toolchain must be MinGW 64-bit (the generator string and the `mingw_64` subdirectory name are both MinGW-specific). Using MSVC or another compiler will break `find_package` and `windeployqt` resolution.
- The Qt install location is absolute and non-portable; moving the project requires updating `QT_BASE_DIR` and the `PATH` entries in `run.bat`.
- C-style `/* */` comments are NOT supported in `CMakeLists.txt`; only `#` comments work (a prior build failure was caused by this).

Verify exact API/params against official docs when extending beyond Core/Gui/Widgets.