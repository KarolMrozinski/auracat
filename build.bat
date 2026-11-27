@echo off
REM AuraCat Engine Build Script (Batch Version)

setlocal

echo Building AuraCat Engine...
echo.

REM Create build directory if it doesn't exist
if not exist "build" (
    echo Creating build directory...
    mkdir build
)

cd build

REM Configure the project
echo Configuring project with CMake...
cmake .. -DCMAKE_BUILD_TYPE=Debug

if %errorlevel% neq 0 (
    echo.
    echo Error: CMake configuration failed!
    goto :cleanup
)

REM Build the project
echo Building project...
cmake --build . --config Debug

if %errorlevel% equ 0 (
    echo.
    echo Build completed successfully!
    echo Executable is located at: build\bin\AuraCatEngine.exe
) else (
    echo.
    echo Error: Build failed!
    goto :cleanup
)

:cleanup
cd ..
echo.
pause