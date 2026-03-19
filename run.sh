#!/bin/bash
# ─── CPU Scheduling & Visualization Tool ──────────────────────────
# Auto-compile and run script
# Team: Mit Chakrani (240170116007) & Zenish Patel (240170116054)
# VGEC - Operating System Mini Project 2025-26

echo ""
echo "╔══════════════════════════════════════════════════════╗"
echo "║       CPU SCHEDULING & VISUALIZATION TOOL            ║"
echo "║       Compiling all source files...                  ║"
echo "╚══════════════════════════════════════════════════════╝"
echo ""

# Compile all C files together
gcc main.c fcfs.c sjf.c srtf.c round_robin.c priority.c -o cpu_scheduler

# Check if compilation was successful
if [ $? -eq 0 ]; then
    echo "✅ Compilation successful!"
    echo "🚀 Launching CPU Scheduler..."
    echo ""
    ./cpu_scheduler
else
    echo "❌ Compilation failed! Check your code."
    exit 1
fi
