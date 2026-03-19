#include <stdio.h>

#define MAX_PROCESSES 100
#define MAX_GANTT_SEGMENTS (2 * MAX_PROCESSES + 5)

// Priority Scheduling (Non-preemptive) with simple aging
// Lower priority number = higher priority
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

void priority_scheduling() {
    int n, i;
    int pid[MAX_PROCESSES], at[MAX_PROCESSES], bt[MAX_PROCESSES];
    int pr[MAX_PROCESSES], orig_pr[MAX_PROCESSES];
    int ct[MAX_PROCESSES], tat[MAX_PROCESSES], wt[MAX_PROCESSES], completed[MAX_PROCESSES];
    int gantt_pid[MAX_GANTT_SEGMENTS], gantt_time[MAX_GANTT_SEGMENTS + 1];
    int done = 0, time = 0, gantt_idx = 0;
    float avg_tat = 0.0f, avg_wt = 0.0f;

    printf("\n========================================================\n");
    printf("    Priority Scheduling (Non-Preemptive) + Aging\n");
    printf("    Note: Lower priority number = higher priority\n");
    printf("========================================================\n");

    if (!read_non_negative_int("  Enter number of processes: ", &n) || n <= 0 || n > MAX_PROCESSES) {
        printf("\nInvalid number of processes. Enter a value from 1 to %d.\n", MAX_PROCESSES);
        printf("Press Enter to continue...");
        clear_input_buffer();
        getchar();
        return;
    }

    for (i = 0; i < n; i++) {
        char prompt[64];
        pid[i] = i + 1;
        completed[i] = 0;

        snprintf(prompt, sizeof(prompt), "  Process %d -> Arrival Time : ", i + 1);
        if (!read_non_negative_int(prompt, &at[i])) {
            printf("\nInvalid arrival time.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }

        snprintf(prompt, sizeof(prompt), "  Process %d -> Burst Time   : ", i + 1);
        if (!read_non_negative_int(prompt, &bt[i]) || bt[i] == 0) {
            printf("\nInvalid burst time. Enter a value greater than 0.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }

        snprintf(prompt, sizeof(prompt), "  Process %d -> Priority     : ", i + 1);
        if (!read_non_negative_int(prompt, &pr[i]) || pr[i] == 0) {
            printf("\nInvalid priority. Enter a value greater than 0.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }
        orig_pr[i] = pr[i];
    }

    gantt_time[0] = 0;
    printf("\n  AGING SIMULATION:\n");
    printf("  (Waiting ready processes get +1 priority boost every 5 time units)\n\n");

    while (done < n) {
        int min_pr = 2147483647;
        int sel = -1;
        int next_arrival = 2147483647;

        if (time > 0 && (time % 5 == 0)) {
            for (i = 0; i < n; i++) {
                if (!completed[i] && at[i] <= time && pr[i] > 1) {
                    int old = pr[i];
                    pr[i]--;
                    if (pr[i] != old) {
                        printf("  [Aging] P%d priority boosted: %d -> %d\n", pid[i], old, pr[i]);
                    }
                }
            }
        }

        for (i = 0; i < n; i++) {
            if (!completed[i]) {
                if (at[i] <= time) {
                    if (pr[i] < min_pr || (pr[i] == min_pr && at[i] < at[sel])) {
                        min_pr = pr[i];
                        sel = i;
                    }
                } else if (at[i] < next_arrival) {
                    next_arrival = at[i];
                }
            }
        }

        if (sel == -1) {
            if (next_arrival == 2147483647 || gantt_idx >= MAX_GANTT_SEGMENTS) {
                printf("\nInternal scheduling error in Priority Scheduling.\n");
                printf("Press Enter to continue...");
                clear_input_buffer();
                getchar();
                return;
            }
            gantt_pid[gantt_idx] = -1;
            gantt_time[gantt_idx + 1] = next_arrival;
            gantt_idx++;
            time = next_arrival;
            continue;
        }

        if (gantt_idx >= MAX_GANTT_SEGMENTS) {
            printf("\nGantt chart buffer overflow in Priority Scheduling.\n");
            printf("Press Enter to continue...");
            clear_input_buffer();
            getchar();
            return;
        }

        gantt_pid[gantt_idx] = pid[sel];
        time += bt[sel];
        gantt_time[gantt_idx + 1] = time;
        gantt_idx++;
        ct[sel] = time;
        completed[sel] = 1;
        done++;
    }

    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        avg_tat += (float)tat[i];
        avg_wt += (float)wt[i];
    }

    printf("\n  GANTT CHART:\n  |");
    for (i = 0; i < gantt_idx; i++) {
        if (gantt_pid[i] == -1) {
            printf(" IDLE |");
        } else {
            printf(" P%d |", gantt_pid[i]);
        }
    }
    printf("\n  ");
    for (i = 0; i <= gantt_idx; i++) {
        printf("%-7d", gantt_time[i]);
    }
    printf("\n");

    printf("\n  RESULTS TABLE:\n");
    printf("  +------+-------+-------+-------+-------+-------+-------+\n");
    printf("  | PID  | AT    | BT    | PR    | CT    | TAT   | WT    |\n");
    printf("  +------+-------+-------+-------+-------+-------+-------+\n");
    for (i = 0; i < n; i++) {
        printf("  | P%-3d | %-5d | %-5d | %-5d | %-5d | %-5d | %-5d |\n",
               pid[i], at[i], bt[i], orig_pr[i], ct[i], tat[i], wt[i]);
    }
    printf("  +------+-------+-------+-------+-------+-------+-------+\n");
    printf("\n  Average Turnaround Time : %.2f\n", avg_tat / n);
    printf("  Average Waiting Time    : %.2f\n\n", avg_wt / n);

    printf("  Press Enter to continue...");
    clear_input_buffer();
    getchar();
}
