@echo off
echo ========================================
echo   MINILANG COMPILER
echo ========================================
echo.

echo Compiling...
gcc src/*.c -o compiler.exe

if %errorlevel% == 0 (
    echo.
    echo [SUCCESS] Compilation Successful!
    echo.
    echo ========================================
    echo Running Compiler...
    echo ========================================
    echo.
    compiler.exe
) else (
    echo.
    echo [ERROR] Compilation Failed!
    echo.
)

pause