#include <stdio.h>

#define MAX_PROCESSES 100
#define MAX_GANTT_SEGMENTS 20000

// SRTF - Shortest Remaining Time First (Preemptive SJF)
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

void srtf() {
    int n, i;
    int pid[MAX_PROCESSES], at[MAX_PROCESSES], bt[MAX_PROCESSES];
    int rem[MAX_PROCESSES], ct[MAX_PROCESSES], tat[MAX_PROCESSES], wt[MAX_PROCESSES];
    int gantt_pid[MAX_GANTT_SEGMENTS], gantt_time[MAX_GANTT_SEGMENTS + 1];
    int done = 0, time = 0, gantt_idx = 0;
    float avg_tat = 0.0f, avg_wt = 0.0f;

    printf("\n========================================================\n");
    printf("    SRTF - Shortest Remaining Time First (Preemptive)\n");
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

        snprintf(prompt, sizeof(prompt), "  Process %d -> Arrival Time: ", i + 1);
        if (!read_non_negative_int(prompt, &at[i])) {
            printf("\nInvalid arrival time.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }

        snprintf(prompt, sizeof(prompt), "  Process %d -> Burst Time  : ", i + 1);
        if (!read_non_negative_int(prompt, &bt[i]) || bt[i] == 0) {
            printf("\nInvalid burst time. Enter a value greater than 0.\n");
            printf("Press Enter to continue...");
            getchar();
            return;
        }

        rem[i] = bt[i];
    }

    gantt_time[0] = 0;

    while (done < n) {
        int sel = -1;
        int min_rem = 2147483647;

        for (i = 0; i < n; i++) {
            if (rem[i] > 0 && at[i] <= time && rem[i] < min_rem) {
                min_rem = rem[i];
                sel = i;
            }
        }

        if (sel == -1) {
            int next_at = 2147483647;
            for (i = 0; i < n; i++) {
                if (rem[i] > 0 && at[i] < next_at) {
                    next_at = at[i];
                }
            }

            if (next_at == 2147483647 || gantt_idx >= MAX_GANTT_SEGMENTS) {
                printf("\nInternal scheduling error in SRTF.\n");
                printf("Press Enter to continue...");
                clear_input_buffer();
                getchar();
                return;
            }

            if (next_at > time) {
                if (gantt_idx > 0 && gantt_pid[gantt_idx - 1] == -1) {
                    gantt_time[gantt_idx] = next_at;
                } else {
                    gantt_pid[gantt_idx] = -1;
                    gantt_time[gantt_idx + 1] = next_at;
                    gantt_idx++;
                }
                time = next_at;
            }
            continue;
        }

        if (gantt_idx >= MAX_GANTT_SEGMENTS) {
            printf("\nGantt chart buffer overflow in SRTF.\n");
            printf("Press Enter to continue...");
            clear_input_buffer();
            getchar();
            return;
        }

        if (gantt_idx > 0 && gantt_pid[gantt_idx - 1] == pid[sel]) {
            gantt_time[gantt_idx] = time + 1;
        } else {
            gantt_pid[gantt_idx] = pid[sel];
            gantt_time[gantt_idx + 1] = time + 1;
            gantt_idx++;
        }

        rem[sel]--;
        time++;

        if (rem[sel] == 0) {
            ct[sel] = time;
            done++;
        }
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
