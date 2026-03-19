@echo off
echo ╔══════════════════════════════════════════════════════╗
echo ║       CPU SCHEDULING AND VISUALIZATION TOOL          ║
echo ║       Compiling all source files...                  ║
echo ╚══════════════════════════════════════════════════════╝
echo.

gcc main.c fcfs.c sjf.c srtf.c round_robin.c priority.c -o cpu_scheduler.exe

if %errorlevel% == 0 (
    echo Compilation successful!
    echo Launching CPU Scheduler...
    echo.
    cpu_scheduler.exe
) else (
    echo Compilation FAILED!
    echo Make sure GCC is installed.
    echo Download from: https://www.mingw-w64.org/
    pause
)
