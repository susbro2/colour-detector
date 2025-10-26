@echo off
echo Downloading and installing w64devkit (Portable MinGW)...
echo This will fix the C++ header file errors.

curl -L -o w64devkit.zip "https://github.com/skeeto/w64devkit/releases/download/v1.21.0/w64devkit-1.21.0.zip"
if exist w64devkit.zip (
    echo Extracting compiler...
    powershell -command "Expand-Archive -Path 'w64devkit.zip' -DestinationPath '.'"
    del w64devkit.zip
    echo.
    echo Compiler installed to: %cd%\w64devkit
    echo Add this to your PATH: %cd%\w64devkit\bin
    echo.
    echo Run this command to test: w64devkit\bin\g++ --version
) else (
    echo Download failed. Please install a C++ compiler manually.
)
pause