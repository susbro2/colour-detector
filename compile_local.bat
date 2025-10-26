@echo off
set PATH=%cd%\w64devkit\bin;%PATH%
if exist "w64devkit\bin\g++.exe" (
    echo Compiling with local compiler...
    g++ -std=c++17 -Wall -O2 colors_dedector_cpp.cpp -o color_detector.exe
    if %errorlevel% equ 0 (
        echo Compilation successful!
        color_detector.exe
    ) else (
        echo Compilation failed!
    )
) else (
    echo Local compiler not found. Run setup_compiler.bat first.
)
pause