@echo off
setlocal

set PATH=E:\environment\compilers\msys64\mingw64\bin;E:\environment\compilers\msys64\usr\bin;E:\environment\frameworks\qt\Tools\CMake_64\bin;%PATH%

cd /d "%~dp0"

if not exist build (
    mkdir build
)

cd build

cmake -G "MinGW Makefiles" ..
if %errorlevel% neq 0 (
    echo CMake配置失败
    pause
    exit /b 1
)

cmake --build . --target run
if %errorlevel% neq 0 (
    echo 构建失败
    pause
    exit /b 1
)

endlocal
