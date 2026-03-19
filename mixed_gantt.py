import matplotlib.pyplot as plt
import matplotlib.patches as mpatches
import numpy as np

# ─── COLOR SCHEME ─────────────────────────────────────────────────
BG_COLOR   = "#0A0F1A"
CARD_COLOR = "#0D1526"
BLUE       = "#0EA5E9"
CYAN       = "#06B6D4"
GREEN      = "#10B981"
GOLD       = "#F59E0B"
PURPLE     = "#A78BFA"
RED        = "#EF4444"
WHITE      = "#FFFFFF"
GRAY       = "#64748B"
NAVY       = "#0F1E35"

PROCESS_COLORS = [BLUE, CYAN, GREEN, GOLD, PURPLE, RED, "#F97316", "#EC4899"]

# ══════════════════════════════════════════════════════════════════
# SCHEDULING ALGORITHMS
# ══════════════════════════════════════════════════════════════════

def run_fcfs(processes):
    procs = sorted(processes, key=lambda x: x["at"])
    gantt, time, results = [], 0, []
    for p in procs:
        if time < p["at"]:
            gantt.append({"pid": "IDLE", "start": time, "end": p["at"], "color": GRAY})
            time = p["at"]
        start = time
        time += p["bt"]
        gantt.append({"pid": p["pid"], "start": start, "end": time, "color": p["color"]})
        tat = time - p["at"]
        results.append({**p, "ct": time, "tat": tat, "wt": tat - p["bt"]})
    return gantt, results

def run_sjf(processes):
    procs = [dict(p) for p in processes]
    gantt, time, completed, results = [], 0, [], []
    while len(completed) < len(procs):
        available = [p for p in procs if p["at"] <= time and p["pid"] not in completed]
        if not available:
            next_at = min(p["at"] for p in procs if p["pid"] not in completed)
            gantt.append({"pid": "IDLE", "start": time, "end": next_at, "color": GRAY})
            time = next_at
            continue
        sel = min(available, key=lambda x: x["bt"])
        start = time
        time += sel["bt"]
        gantt.append({"pid": sel["pid"], "start": start, "end": time, "color": sel["color"]})
        tat = time - sel["at"]
        results.append({**sel, "ct": time, "tat": tat, "wt": tat - sel["bt"]})
        completed.append(sel["pid"])
    return gantt, results

def run_srtf(processes):
    procs = [dict(p, rem=p["bt"]) for p in processes]
    gantt, time, completed, results, prev_pid = [], 0, [], [], None
    while len(completed) < len(procs):
        available = [p for p in procs if p["at"] <= time and p["pid"] not in completed]
        if not available:
            if gantt and gantt[-1]["pid"] == "IDLE":
                gantt[-1]["end"] += 1
            else:
                gantt.append({"pid": "IDLE", "start": time, "end": time+1, "color": GRAY})
            time += 1
            continue
        sel = min(available, key=lambda x: x["rem"])
        if sel["pid"] != prev_pid:
            gantt.append({"pid": sel["pid"], "start": time, "end": time+1, "color": sel["color"]})
        else:
            gantt[-1]["end"] += 1
        sel["rem"] -= 1
        time += 1
        prev_pid = sel["pid"]
        if sel["rem"] == 0:
            tat = time - sel["at"]
            results.append({**sel, "ct": time, "tat": tat, "wt": tat - sel["bt"]})
            completed.append(sel["pid"])
    merged = []
    for g in gantt:
        if merged and merged[-1]["pid"] == g["pid"]:
            merged[-1]["end"] = g["end"]
        else:
            merged.append(dict(g))
    return merged, results

def run_rr(processes, tq):
    procs = [dict(p, rem=p["bt"]) for p in processes]
    queue, in_queue, gantt, time, completed, results = [], set(), [], 0, [], []
    for p in sorted(procs, key=lambda x: x["at"]):
        if p["at"] == 0:
            queue.append(p); in_queue.add(p["pid"])
    while len(completed) < len(procs):
        if not queue:
            next_at = min(p["at"] for p in procs if p["pid"] not in completed)
            gantt.append({"pid": "IDLE", "start": time, "end": next_at, "color": GRAY})
            time = next_at
            for p in sorted(procs, key=lambda x: x["at"]):
                if p["at"] <= time and p["pid"] not in completed and p["pid"] not in in_queue:
                    queue.append(p); in_queue.add(p["pid"])
            continue
        cur = queue.pop(0)
        exec_t = min(cur["rem"], tq)
        gantt.append({"pid": cur["pid"], "start": time, "end": time+exec_t, "color": cur["color"]})
        time += exec_t
        cur["rem"] -= exec_t
        for p in sorted(procs, key=lambda x: x["at"]):
            if p["at"] <= time and p["pid"] not in completed and p["pid"] not in in_queue:
                queue.append(p); in_queue.add(p["pid"])
        if cur["rem"] == 0:
            tat = time - cur["at"]
            results.append({**cur, "ct": time, "tat": tat, "wt": tat - cur["bt"]})
            completed.append(cur["pid"])
        else:
            queue.append(cur)
    return gantt, results

def run_priority(processes):
    procs = [dict(p) for p in processes]
    gantt, time, completed, results = [], 0, [], []
    while len(completed) < len(procs):
        available = [p for p in procs if p["at"] <= time and p["pid"] not in completed]
        if not available:
            next_at = min(p["at"] for p in procs if p["pid"] not in completed)
            gantt.append({"pid": "IDLE", "start": time, "end": next_at, "color": GRAY})
            time = next_at
            continue
        sel = min(available, key=lambda x: x["pr"])
        start = time
        time += sel["bt"]
        gantt.append({"pid": sel["pid"], "start": start, "end": time, "color": sel["color"]})
        tat = time - sel["at"]
        results.append({**sel, "ct": time, "tat": tat, "wt": tat - sel["bt"]})
        completed.append(sel["pid"])
    return gantt, results

# ══════════════════════════════════════════════════════════════════
# DRAW SINGLE GANTT CHART (mini — used inside the big figure)
# ══════════════════════════════════════════════════════════════════

def draw_mini_gantt(ax, gantt, algo_name, tq=0):
    ax.set_facecolor(CARD_COLOR)
    max_time = max(g["end"] for g in gantt) if gantt else 1

    for g in gantt:
        w = g["end"] - g["start"]
        ax.barh(0.5, w, left=g["start"], height=0.45,
                color=g["color"], edgecolor=BG_COLOR, linewidth=1,
                alpha=0.9 if g["pid"] != "IDLE" else 0.35)
        if w > 0:
            ax.text(g["start"] + w/2, 0.5, g["pid"],
                    ha="center", va="center", fontsize=7.5, fontweight="bold",
                    color=WHITE if g["pid"] != "IDLE" else GRAY)
        ax.text(g["start"], 0.17, str(g["start"]),
                ha="center", fontsize=6.5, color=GRAY)

    ax.text(max_time, 0.17, str(max_time), ha="center", fontsize=6.5, color=GRAY)
    ax.axhline(y=0.2, color=GRAY, linewidth=0.6, alpha=0.4)
    ax.set_xlim(-0.3, max_time + 0.3)
    ax.set_ylim(0, 1.0)
    ax.set_yticks([])
    ax.set_xticks([])

    tq_str = f" (TQ={tq})" if tq > 0 else ""
    ax.set_title(f"{algo_name}{tq_str}", color=BLUE,
                 fontsize=9, fontweight="bold", pad=4)

    for spine in ["top", "right", "left", "bottom"]:
        ax.spines[spine].set_color(BLUE)
        ax.spines[spine].set_linewidth(0.8)

# ══════════════════════════════════════════════════════════════════
# DRAW MIXED COMBINED CHART — THE MAIN FUNCTION
# ══════════════════════════════════════════════════════════════════

def draw_mixed_chart(all_gantt, all_results, tq=0):
    algos      = list(all_results.keys())
    avg_wts    = [round(sum(r["wt"]  for r in all_results[a]) / len(all_results[a]), 2) for a in algos]
    avg_tats   = [round(sum(r["tat"] for r in all_results[a]) / len(all_results[a]), 2) for a in algos]
    algo_colors = [BLUE, CYAN, GREEN, GOLD, PURPLE]

    # ── Figure layout ──────────────────────────────────────────────
    # Row 1: 5 mini Gantt charts
    # Row 2: Grouped bar chart (WT + TAT side by side)
    # Row 3: Summary table
    fig = plt.figure(figsize=(18, 13))
    fig.patch.set_facecolor(BG_COLOR)

    # Title
    fig.suptitle(
        "CPU Scheduling & Visualization Tool  —  Complete Performance Analysis\n"
        "Mit Chakrani (240170116007)   |   Zenish Patel (240170116054)   |   VGEC OS Project 2025–26",
        color=WHITE, fontsize=13, fontweight="bold", y=0.98
    )

    # ── ROW 1: Mini Gantt charts ───────────────────────────────────
    gantt_axes = []
    for i, algo in enumerate(algos):
        ax = fig.add_axes([0.02 + i*0.196, 0.72, 0.185, 0.20])
        tq_val = tq if algo == "Round Robin" else 0
        draw_mini_gantt(ax, all_gantt[algo], algo, tq_val)
        gantt_axes.append(ax)

    # Label above row
    fig.text(0.5, 0.945, "GANTT CHARTS — All 5 Algorithms",
             ha="center", color=BLUE, fontsize=10,
             fontweight="bold", style="italic")

    # ── ROW 2: Grouped bar chart ───────────────────────────────────
    ax_bar = fig.add_axes([0.06, 0.34, 0.88, 0.32])
    ax_bar.set_facecolor(CARD_COLOR)

    x = np.arange(len(algos))
    bar_w = 0.32

    # WT bars
    bars_wt = ax_bar.bar(x - bar_w/2, avg_wts, bar_w,
                          color=algo_colors, edgecolor=BG_COLOR,
                          linewidth=1.2, alpha=0.85, label="Avg Waiting Time (WT)")

    # TAT bars — lighter shade (hatched)
    bars_tat = ax_bar.bar(x + bar_w/2, avg_tats, bar_w,
                           color=algo_colors, edgecolor=WHITE,
                           linewidth=1, alpha=0.45, hatch="///",
                           label="Avg Turnaround Time (TAT)")

    # Value labels on bars
    for bar, val in zip(bars_wt, avg_wts):
        ax_bar.text(bar.get_x() + bar.get_width()/2,
                    bar.get_height() + 0.08,
                    f"{val}", ha="center", va="bottom",
                    color=WHITE, fontsize=9, fontweight="bold")

    for bar, val in zip(bars_tat, avg_tats):
        ax_bar.text(bar.get_x() + bar.get_width()/2,
                    bar.get_height() + 0.08,
                    f"{val}", ha="center", va="bottom",
                    color=WHITE, fontsize=9, fontweight="bold")

    # Highlight best WT
    best_wt_idx  = avg_wts.index(min(avg_wts))
    best_tat_idx = avg_tats.index(min(avg_tats))

    bars_wt[best_wt_idx].set_edgecolor(GREEN)
    bars_wt[best_wt_idx].set_linewidth(3)
    bars_tat[best_tat_idx].set_edgecolor(GREEN)
    bars_tat[best_tat_idx].set_linewidth(3)

    # Best star label
    ax_bar.text(
        x[best_wt_idx] - bar_w/2,
        avg_wts[best_wt_idx] + max(avg_wts)*0.08,
        "★ BEST WT", ha="center", color=GREEN,
        fontsize=8, fontweight="bold"
    )
    ax_bar.text(
        x[best_tat_idx] + bar_w/2,
        avg_tats[best_tat_idx] + max(avg_tats)*0.08,
        "★ BEST TAT", ha="center", color=GREEN,
        fontsize=8, fontweight="bold"
    )

    ax_bar.set_xticks(x)
    ax_bar.set_xticklabels(algos, color=WHITE, fontsize=10, fontweight="bold")
    ax_bar.set_ylabel("Time Units", color=GRAY, fontsize=10)
    ax_bar.tick_params(colors=GRAY, axis="y")
    ax_bar.set_title("Average Waiting Time vs Average Turnaround Time — All Algorithms",
                     color=BLUE, fontsize=11, fontweight="bold", pad=8)

    for spine in ["top", "right"]:
        ax_bar.spines[spine].set_visible(False)
    ax_bar.spines["left"].set_color(GRAY)
    ax_bar.spines["bottom"].set_color(GRAY)

    # Grid lines
    ax_bar.yaxis.grid(True, color=GRAY, alpha=0.2, linewidth=0.7)
    ax_bar.set_axisbelow(True)

    # Legend
    wt_patch  = mpatches.Patch(color=WHITE, alpha=0.85, label="Avg Waiting Time (WT)  — Solid bars")
    tat_patch = mpatches.Patch(color=WHITE, alpha=0.45, hatch="///", label="Avg Turnaround Time (TAT) — Hatched bars")
    ax_bar.legend(handles=[wt_patch, tat_patch],
                  facecolor=BG_COLOR, edgecolor=BLUE,
                  labelcolor=WHITE, fontsize=9,
                  loc="upper right")

    # ── ROW 3: Summary Table ───────────────────────────────────────
    ax_tbl = fig.add_axes([0.06, 0.01, 0.88, 0.29])
    ax_tbl.set_facecolor(BG_COLOR)
    ax_tbl.axis("off")

    # Build table data
    col_labels = ["Algorithm", "Type",
                  "Avg WT", "Avg TAT",
                  "Starvation?", "Best For",
                  "Recommended?"]

    algo_info = {
        "FCFS":         ("Non-Preemptive",  "No",          "Simple batch jobs"),
        "SJF":          ("Non-Preemptive",  "Yes",         "Known burst times"),
        "SRTF":         ("Preemptive",      "Yes",         "Min wait time"),
        "Round Robin":  ("Preemptive (TQ)", "No",          "Time-sharing OS"),
        "Priority":     ("Both",            "Yes (Aging)", "Real-time systems"),
    }

    best_wt_algo  = algos[best_wt_idx]
    best_tat_algo = algos[best_tat_idx]
    recommended   = best_wt_algo if best_wt_algo == best_tat_algo else best_tat_algo

    table_data = []
    for i, algo in enumerate(algos):
        info = algo_info.get(algo, ("—", "—", "—"))
        rec  = "★ YES" if algo == recommended else "—"
        table_data.append([algo, info[0],
                           f"{avg_wts[i]}", f"{avg_tats[i]}",
                           info[1], info[2], rec])

    table = ax_tbl.table(
        cellText=table_data,
        colLabels=col_labels,
        loc="center",
        cellLoc="center"
    )
    table.auto_set_font_size(False)
    table.set_fontsize(9.5)
    table.scale(1, 2.0)

    # Header style
    for j in range(len(col_labels)):
        table[0, j].set_facecolor(BLUE)
        table[0, j].set_text_props(color=BG_COLOR, fontweight="bold")
        table[0, j].set_edgecolor(BG_COLOR)

    # Row styles
    for i in range(1, len(algos)+1):
        algo_name = algos[i-1]
        row_color = CARD_COLOR
        text_color = WHITE

        # Highlight recommended row
        if algo_name == recommended:
            row_color = "#052e16"  # dark green
            text_color = GREEN

        for j in range(len(col_labels)):
            table[i, j].set_facecolor(row_color)
            table[i, j].set_text_props(color=text_color)
            table[i, j].set_edgecolor(NAVY)

        # Color the WT and TAT cells
        table[i, 2].set_text_props(color=GOLD, fontweight="bold")
        table[i, 3].set_text_props(color=CYAN, fontweight="bold")

        # Star recommended cell
        if algo_name == recommended:
            table[i, 6].set_facecolor("#064e3b")
            table[i, 6].set_text_props(color=GREEN, fontweight="bold")

    # Recommendation text
    ax_tbl.text(0.5, -0.05,
                f"🏆  Recommended Algorithm: {recommended}  "
                f"(Lowest Avg WT: {min(avg_wts)}  |  Lowest Avg TAT: {min(avg_tats)})",
                transform=ax_tbl.transAxes,
                color=GREEN, fontsize=11, fontweight="bold",
                ha="center", va="center")

    plt.savefig("mixed_gantt_comparison.png",
                dpi=150, bbox_inches="tight",
                facecolor=BG_COLOR)
    print("\n  \033[1;32m✅ Mixed chart saved: mixed_gantt_comparison.png\033[0m")
    plt.show()


# ══════════════════════════════════════════════════════════════════
# INPUT & MAIN
# ══════════════════════════════════════════════════════════════════

def get_processes():
    print("\n\033[1;36m  Enter number of processes: \033[0m", end="")
    n = int(input())
    processes = []
    for i in range(n):
        print(f"\n\033[1;33m  --- Process P{i+1} ---\033[0m")
        at = int(input("  Arrival Time : "))
        bt = int(input("  Burst Time   : "))
        pr = int(input("  Priority     : "))
        processes.append({
            "pid": f"P{i+1}", "at": at, "bt": bt, "pr": pr,
            "color": PROCESS_COLORS[i % len(PROCESS_COLORS)]
        })
    print("\n\033[1;36m  Enter Time Quantum for Round Robin: \033[0m", end="")
    tq = int(input())
    return processes, tq


def main():
    print("\033[1;36m")
    print("╔══════════════════════════════════════════════════════╗")
    print("║   CPU SCHEDULING — MIXED GANTT CHART GENERATOR      ║")
    print("║   Mit Chakrani (240170116007)                        ║")
    print("║   Zenish Patel  (240170116054)                       ║")
    print("║   VGEC — OS Project 2025-26                          ║")
    print("╚══════════════════════════════════════════════════════╝")
    print("\033[0m")
    print("  Enter process details ONCE — runs ALL 5 algorithms\n")

    processes, tq = get_processes()

    print("\n\033[1;33m  Running all algorithms...\033[0m")

    all_gantt   = {}
    all_results = {}

    g, r = run_fcfs([dict(p) for p in processes])
    all_gantt["FCFS"]        = g; all_results["FCFS"]        = r

    g, r = run_sjf([dict(p) for p in processes])
    all_gantt["SJF"]         = g; all_results["SJF"]         = r

    g, r = run_srtf([dict(p) for p in processes])
    all_gantt["SRTF"]        = g; all_results["SRTF"]        = r

    g, r = run_rr([dict(p) for p in processes], tq)
    all_gantt["Round Robin"] = g; all_results["Round Robin"] = r

    g, r = run_priority([dict(p) for p in processes])
    all_gantt["Priority"]    = g; all_results["Priority"]    = r

    print("\033[1;32m  All algorithms done! Generating mixed chart...\033[0m")
    draw_mixed_chart(all_gantt, all_results, tq)


if __name__ == "__main__":
    main()
