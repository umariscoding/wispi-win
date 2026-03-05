@echo off
REM Build script for wispi-win on Windows

setlocal enabledelayedexpansion

set BUILD_TYPE=%1
if "!BUILD_TYPE!"=="" set BUILD_TYPE=Release

echo Building wispi-win (!BUILD_TYPE!)...

REM Create build directory
if not exist build mkdir build
cd build

REM Configure
cmake -G "Visual Studio 17 2022" -A x64 -DCMAKE_BUILD_TYPE=!BUILD_TYPE! ..
if errorlevel 1 (
    echo CMake configuration failed!
    exit /b 1
)

REM Build
cmake --build . --config !BUILD_TYPE! --parallel
if errorlevel 1 (
    echo Build failed!
    exit /b 1
)

echo.
echo Build complete! Output: build\!BUILD_TYPE!\wispi.exe
echo.

cd ..
endlocal
