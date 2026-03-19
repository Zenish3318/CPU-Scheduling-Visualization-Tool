#include <stdio.h>

#define MAX_PROCESSES 100
#define MAX_SEGMENTS (2 * MAX_PROCESSES + 1)
#define CELL_WIDTH 7

// FCFS - First Come First Served
// Non-preemptive: processes run in order of arrival time.
// Formula: TAT = CT - AT, WT = TAT - BT

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_non_negative_int(const char *prompt, int *out) {
    int value;
    printf("%s", prompt);
    if (scanf("%d", &value) != 1 || value < 0) {
        clear_input_buffer();
        return 0;
    }
    *out = value;
    return 1;
}

void fcfs() {
    int n, i, j;
    int pid[MAX_PROCESSES], at[MAX_PROCESSES], bt[MAX_PROCESSES];
    int ct[MAX_PROCESSES], tat[MAX_PROCESSES], wt[MAX_PROCESSES];
    int seg_pid[MAX_SEGMENTS], seg_start[MAX_SEGMENTS], seg_end[MAX_SEGMENTS];
    int seg_count = 0;
    float avg_tat = 0.0f, avg_wt = 0.0f;

    printf("\n========================================================\n");
    printf("         FCFS - First Come First Served\n");
    printf("========================================================\n");

    if (!read_non_negative_int("  Enter number of processes: ", &n) || n <= 0 || n > MAX_PROCESSES) {
        printf("\nInvalid number of processes. Enter a value from 1 to %d.\n", MAX_PROCESSES);
        printf("Press Enter to continue...");
        clear_input_buffer();
        getchar();
        return;
    }

    printf("\n  Enter Process Details:\n");
    for (i = 0; i < n; i++) {
        char prompt[64];

        snprintf(prompt, sizeof(prompt), "  Process %d -> Arrival Time: ", i + 1);
        if (!read_non_negative_int(prompt, &at[i])) {
            printf("\nInvalid arrival time. Please enter a non-negative integer.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }

        snprintf(prompt, sizeof(prompt), "  Process %d -> Burst Time  : ", i + 1);
        if (!read_non_negative_int(prompt, &bt[i]) || bt[i] == 0) {
            printf("\nInvalid burst time. Please enter an integer greater than 0.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }

        pid[i] = i + 1;
    }

    // Sort by arrival time (bubble sort)
    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (at[j] > at[j + 1]) {
                int tmp;
                tmp = at[j];
                at[j] = at[j + 1];
                at[j + 1] = tmp;

                tmp = bt[j];
                bt[j] = bt[j + 1];
                bt[j + 1] = tmp;

                tmp = pid[j];
                pid[j] = pid[j + 1];
                pid[j + 1] = tmp;
            }
        }
    }

    // Calculate completion time
    ct[0] = at[0] + bt[0];
    for (i = 1; i < n; i++) {
        if (ct[i - 1] < at[i]) {
            ct[i] = at[i] + bt[i]; // CPU was idle
        } else {
            ct[i] = ct[i - 1] + bt[i];
        }
    }

    // Calculate TAT and WT
    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        avg_tat += (float)tat[i];
        avg_wt += (float)wt[i];
    }

    // Build explicit Gantt segments (including idle periods)
    {
        int current = 0;
        for (i = 0; i < n; i++) {
            if (current < at[i] && seg_count < MAX_SEGMENTS) {
                seg_pid[seg_count] = -1;
                seg_start[seg_count] = current;
                seg_end[seg_count] = at[i];
                seg_count++;
                current = at[i];
            }

            if (seg_count < MAX_SEGMENTS) {
                seg_pid[seg_count] = pid[i];
                seg_start[seg_count] = current;
                seg_end[seg_count] = current + bt[i];
                seg_count++;
                current += bt[i];
            }
        }
    }

    // Print Gantt chart with fixed-width cells for cleaner alignment
    printf("\n  GANTT CHART:\n");
    printf("  ");
    for (i = 0; i < seg_count; i++) {
        int k;
        printf("+");
        for (k = 0; k < CELL_WIDTH; k++) {
            printf("-");
        }
    }
    printf("+\n");

    printf("  ");
    for (i = 0; i < seg_count; i++) {
        if (seg_pid[i] == -1) {
            printf("| %-*s", CELL_WIDTH - 1, "IDLE");
        } else {
            printf("| P%-*d", CELL_WIDTH - 2, seg_pid[i]);
        }
    }
    printf("|\n");

    printf("  ");
    for (i = 0; i < seg_count; i++) {
        int k;
        printf("+");
        for (k = 0; k < CELL_WIDTH; k++) {
            printf("-");
        }
    }
    printf("+\n");

    printf("  %-*d", CELL_WIDTH + 1, seg_count > 0 ? seg_start[0] : 0);
    for (i = 0; i < seg_count; i++) {
        printf("%-*d", CELL_WIDTH + 1, seg_end[i]);
    }
    printf("\n");

    // Print results table (ASCII only)
    printf("\n  RESULTS TABLE:\n");
    printf("  +------+-------+-------+-------+-------+-------+\n");
    printf("  | PID  | AT    | BT    | CT    | TAT   | WT    |\n");
    printf("  +------+-------+-------+-------+-------+-------+\n");
    for (i = 0; i < n; i++) {
        printf("  | P%-3d | %-5d | %-5d | %-5d | %-5d | %-5d |\n",
               pid[i], at[i], bt[i], ct[i], tat[i], wt[i]);
    }
    printf("  +------+-------+-------+-------+-------+-------+\n");

    printf("\n  Average Turnaround Time : %.2f\n", avg_tat / n);
    printf("  Average Waiting Time    : %.2f\n\n", avg_wt / n);

    printf("  Press Enter to continue...");
    clear_input_buffer();
    getchar();
}
