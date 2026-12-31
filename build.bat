@echo off
setlocal

where gcc >nul 2>&1
if errorlevel 1 (
    echo Error: GCC was not found. Install MinGW-w64 or add GCC to PATH. 1>&2
    exit /b 1
)

if exist wood.exe del /q wood.exe
if exist wood.exe (
    echo Error: Could not remove the previous wood.exe. 1>&2
    exit /b 1
)

echo Building wood.exe...
gcc -std=c11 -O2 -Wall -Wextra -pedantic -o wood.exe main.c
if errorlevel 1 (
    echo Build failed. 1>&2
    exit /b 1
)

echo Build complete: wood.exe
