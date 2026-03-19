# CPU Scheduling & Visualization Tool

> **Operating System Mini Project — Sem 4**
> Vishwakarma Government Engineering College (VGEC)
> Academic Year: 2025–2026

---

## 👥 Team Members

| Name | Enrollment No |
|------|--------------|
| Mit Chakrani | 240170116007 |
| Zenish Patel | 240170116054 |

---

## 📌 Project Description

An interactive **CPU Scheduling Simulator** built in C that:
- Accepts process details (Arrival Time, Burst Time, Priority)
- Runs **5 scheduling algorithms** on the same input
- Displays **Gantt Chart** with idle CPU detection
- Auto-calculates **WT, TAT, CT** for every process
- Shows **side-by-side comparison** of all algorithms
- Includes **Starvation & Aging simulation** in Priority Scheduling

---

## ⚙️ Algorithms Implemented

| Algorithm | Type | Key Feature |
|-----------|------|-------------|
| FCFS | Non-Preemptive | Simplest; arrival order |
| SJF | Non-Preemptive | Optimal avg WT |
| SRTF | Preemptive | Minimum possible avg WT |
| Round Robin | Preemptive (TQ) | Fair time-sharing |
| Priority | Non-Preemptive | With Aging to avoid starvation |

---

## 🛠️ Tools Used

- **Language:** C
- **Compiler:** GCC
- **Platform:** Linux / Ubuntu
- **Shell Script:** Auto-compile & run pipeline

---

## 📐 Key Formulas

```
Turnaround Time (TAT) = Completion Time (CT) - Arrival Time (AT)
Waiting Time (WT)     = Turnaround Time (TAT) - Burst Time (BT)
Response Time (RT)    = First Run Time - Arrival Time (AT)
```

---

## 🚀 How to Run

### Option 1 — Using Shell Script (Recommended)
```bash
chmod +x run.sh
./run.sh
```

### Option 2 — Manual Compile
```bash
gcc main.c fcfs.c sjf.c srtf.c round_robin.c priority.c -o cpu_scheduler
./cpu_scheduler
```

---

## 📁 File Structure

```
CPU-Scheduling-Visualization-Tool/
├── main.c           ← Main menu
├── fcfs.c           ← FCFS Algorithm
├── sjf.c            ← SJF Algorithm
├── srtf.c           ← SRTF Algorithm
├── round_robin.c    ← Round Robin Algorithm
├── priority.c       ← Priority + Aging
├── run.sh           ← Auto compile & run
└── README.md        ← This file
```

---

## 💡 Unique Features

1. **Smart Algorithm Recommender** — Suggests best algorithm based on results
2. **Idle CPU Detection** — Shows CPU idle gaps in Gantt chart
3. **Starvation & Aging** — Demonstrates and solves starvation in Priority Scheduling
4. **Side-by-Side Comparison** — All algorithms on same dataset
5. **Shell Script Automation** — One command to compile and run everything
6. **Color-coded Terminal Output** — Easy to read results

---

## 📊 Sample Output

```
╔══════════════════════════════════════════════════════╗
║       CPU SCHEDULING & VISUALIZATION TOOL            ║
╚══════════════════════════════════════════════════════╝

  GANTT CHART:
  | P1 | P2 | P3 | IDLE | P1 |
  0    2    4    6      8    10

  RESULTS TABLE:
  ┌──────┬──────┬──────┬──────┬──────┬──────┐
  │  PID │  AT  │  BT  │  CT  │  TAT │  WT  │
  ├──────┼──────┼──────┼──────┼──────┼──────┤
  │  P1  │  0   │  2   │  10  │  10  │  8   │
  │  P2  │  1   │  2   │  4   │  3   │  1   │
  │  P3  │  2   │  2   │  6   │  4   │  2   │
  └──────┴──────┴──────┴──────┴──────┴──────┘

  Average Turnaround Time : 5.67
  Average Waiting Time    : 3.67
```

---

## 🔗 Project Video

[Click here to watch demo video](#)

---

*Subject: Operating System | VGEC | 2025-2026*
