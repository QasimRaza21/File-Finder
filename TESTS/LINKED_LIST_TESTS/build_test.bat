@echo off
setlocal
cd /d "%~dp0"
gcc -I ../../src/ test1.c ../../src/linked_list.c -o test1.exe
if errorlevel 1 (
    echo Build failed
    exit /b 1
)
echo Build succeeded
