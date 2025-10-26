@echo off
echo Compiling C++ Color Detector...
g++ -std=c++17 -Wall -O2 colors_dedector_cpp.cpp -o color_detector.exe
if %errorlevel% equ 0 (
    echo Compilation successful! Run with: color_detector.exe
) else (
    echo Compilation failed!
)
pause