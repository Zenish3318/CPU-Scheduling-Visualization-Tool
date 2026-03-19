#include <stdio.h>

#define MAX_PROCESSES 100
#define MAX_GANTT_SEGMENTS 20000
#define MAX_QUEUE 20000

// Round Robin (Preemptive - time quantum based)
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

void round_robin() {
    int n, i, tq;
    int pid[MAX_PROCESSES], at[MAX_PROCESSES], bt[MAX_PROCESSES], rem[MAX_PROCESSES];
    int ct[MAX_PROCESSES], tat[MAX_PROCESSES], wt[MAX_PROCESSES];
    int completed[MAX_PROCESSES], in_queue[MAX_PROCESSES];
    int queue[MAX_QUEUE], front = 0, rear = 0, q_count = 0;
    int gantt_pid[MAX_GANTT_SEGMENTS], gantt_time[MAX_GANTT_SEGMENTS + 1];
    int gantt_idx = 0, time = 0, done = 0;
    float avg_tat = 0.0f, avg_wt = 0.0f;

    printf("\n========================================================\n");
    printf("         Round Robin - Preemptive (Time Quantum)\n");
    printf("========================================================\n");

    if (!read_non_negative_int("  Enter number of processes: ", &n) || n <= 0 || n > MAX_PROCESSES) {
        printf("\nInvalid number of processes. Enter a value from 1 to %d.\n", MAX_PROCESSES);
        printf("Press Enter to continue...");
        clear_input_buffer();
        getchar();
        return;
    }

    if (!read_non_negative_int("  Enter Time Quantum       : ", &tq) || tq <= 0) {
        printf("\nInvalid time quantum. Enter a value greater than 0.\n");
        printf("Press Enter to continue...");
        clear_input_buffer();
        getchar();
        return;
    }

    for (i = 0; i < n; i++) {
        char prompt[64];
        pid[i] = i + 1;
        completed[i] = 0;
        in_queue[i] = 0;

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
        for (i = 0; i < n; i++) {
            if (!completed[i] && !in_queue[i] && at[i] <= time && rem[i] > 0) {
                if (q_count >= MAX_QUEUE) {
                    printf("\nQueue overflow in Round Robin.\n");
                    printf("Press Enter to continue...");
                    clear_input_buffer();
                    getchar();
                    return;
                }
                queue[rear] = i;
                rear = (rear + 1) % MAX_QUEUE;
                q_count++;
                in_queue[i] = 1;
            }
        }

        if (q_count == 0) {
            int next_at = 2147483647;
            for (i = 0; i < n; i++) {
                if (!completed[i] && rem[i] > 0 && at[i] < next_at) {
                    next_at = at[i];
                }
            }

            if (next_at == 2147483647 || gantt_idx >= MAX_GANTT_SEGMENTS) {
                printf("\nInternal scheduling error in Round Robin.\n");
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

        {
            int cur = queue[front];
            int exec;
            front = (front + 1) % MAX_QUEUE;
            q_count--;
            in_queue[cur] = 0;

            exec = (rem[cur] < tq) ? rem[cur] : tq;

            if (gantt_idx >= MAX_GANTT_SEGMENTS) {
                printf("\nGantt chart buffer overflow in Round Robin.\n");
                printf("Press Enter to continue...");
                clear_input_buffer();
                getchar();
                return;
            }

            if (gantt_idx > 0 && gantt_pid[gantt_idx - 1] == pid[cur]) {
                gantt_time[gantt_idx] = time + exec;
            } else {
                gantt_pid[gantt_idx] = pid[cur];
                gantt_time[gantt_idx + 1] = time + exec;
                gantt_idx++;
            }

            time += exec;
            rem[cur] -= exec;

            for (i = 0; i < n; i++) {
                if (!completed[i] && !in_queue[i] && at[i] <= time && rem[i] > 0 && i != cur) {
                    if (q_count >= MAX_QUEUE) {
                        printf("\nQueue overflow in Round Robin.\n");
                        printf("Press Enter to continue...");
                        clear_input_buffer();
                        getchar();
                        return;
                    }
                    queue[rear] = i;
                    rear = (rear + 1) % MAX_QUEUE;
                    q_count++;
                    in_queue[i] = 1;
                }
            }

            if (rem[cur] == 0) {
                ct[cur] = time;
                completed[cur] = 1;
                done++;
            } else {
                if (q_count >= MAX_QUEUE) {
                    printf("\nQueue overflow in Round Robin.\n");
                    printf("Press Enter to continue...");
                    clear_input_buffer();
                    getchar();
                    return;
                }
                queue[rear] = cur;
                rear = (rear + 1) % MAX_QUEUE;
                q_count++;
                in_queue[cur] = 1;
            }
        }
    }

    for (i = 0; i < n; i++) {
        tat[i] = ct[i] - at[i];
        wt[i] = tat[i] - bt[i];
        avg_tat += (float)tat[i];
        avg_wt += (float)wt[i];
    }

    printf("\n  GANTT CHART (TQ = %d):\n  |", tq);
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
