#include <stdio.h>
#include <stdlib.h>

void fcfs();
void sjf();
void srtf();
void round_robin();
void priority_scheduling();

static void clear_screen(void) {
    printf("\033[2J\033[H");
}

static void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static int read_menu_choice(int *choice) {
    printf("\n  Enter your choice: ");
    if (scanf("%d", choice) != 1) {
        clear_input_buffer();
        return 0;
    }
    return 1;
}

static void wait_for_enter(void) {
    printf("Press Enter to continue...");
    clear_input_buffer();
    getchar();
}

static void print_header(void) {
    printf("\n========================================================\n");
    printf("       CPU SCHEDULING & VISUALIZATION TOOL\n");
    printf("       VGEC - Operating System Mini Project\n");
    printf("       Mit Chakrani (240170116007)\n");
    printf("       Zenish Patel (240170116054)\n");
    printf("========================================================\n");
}

int main() {
    int choice;
    do {
        clear_screen();
        print_header();
        printf("\n  SELECT SCHEDULING ALGORITHM:\n");
        printf("  +-------------------------------------------+\n");
        printf("  |  1. FCFS  - First Come First Served      |\n");
        printf("  |  2. SJF   - Shortest Job First (Non-Pre) |\n");
        printf("  |  3. SRTF  - Shortest Remaining Time First|\n");
        printf("  |  4. RR    - Round Robin                  |\n");
        printf("  |  5. Priority Scheduling                  |\n");
        printf("  |  6. Run ALL Algorithms (Compare)         |\n");
        printf("  |  0. Exit                                 |\n");
        printf("  +-------------------------------------------+\n");

        if (!read_menu_choice(&choice)) {
            printf("\n  Invalid input! Please enter a number from 0 to 6.\n");
            wait_for_enter();
            continue;
        }

        switch (choice) {
            case 1: fcfs(); break;
            case 2: sjf(); break;
            case 3: srtf(); break;
            case 4: round_robin(); break;
            case 5: priority_scheduling(); break;
            case 6:
                printf("\n===== RUNNING ALL ALGORITHMS =====\n");
                fcfs();
                sjf();
                srtf();
                round_robin();
                priority_scheduling();
                printf("\nAll algorithms completed! Check results above.\n");
                wait_for_enter();
                break;
            case 0:
                printf("\n  Thank You! - Mit Chakrani & Zenish Patel\n\n");
                break;
            default:
                printf("\n  Invalid choice! Try again.\n");
                wait_for_enter();
        }
    } while (choice != 0);

    return 0;
}
