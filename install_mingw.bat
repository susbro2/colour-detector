@echo off
echo Installing MinGW-w64 via winget...
echo This will install a C++ compiler to fix the header file issues.
echo.
winget install -e --id MSYS2.MSYS2
echo.
echo After installation, run these commands in MSYS2 terminal:
echo pacman -S mingw-w64-ucrt-x86_64-gcc
echo pacman -S mingw-w64-ucrt-x86_64-gdb
echo.
echo Then add C:\msys64\ucrt64\bin to your PATH environment variable.
pause