#include <stdio.h>
#include <limits.h>

#define MAX_PROC 10

typedef struct {
    int pid;
    int arrival;
    int burst;
    int completion;
    int turnaround;
    int waiting;
} Process;

void input_processes(Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].pid = i + 1;
        printf("Process P%d - Arrival Time: ", i + 1);
        scanf("%d", &p[i].arrival);
        printf("Process P%d - Burst Time  : ", i + 1);
        scanf("%d", &p[i].burst);
    }
}

void print_table(Process p[], int n) {
    float total_tat = 0, total_wt = 0;
    printf("\n%-5s %-10s %-10s %-12s %-12s %-10s\n",
           "PID", "Arrival", "Burst", "Completion", "Turnaround", "Waiting");
    printf("---------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("P%-4d %-10d %-10d %-12d %-12d %-10d\n",
               p[i].pid, p[i].arrival, p[i].burst,
               p[i].completion, p[i].turnaround, p[i].waiting);
        total_tat += p[i].turnaround;
        total_wt  += p[i].waiting;
    }
    printf("---------------------------------------------------------------\n");
    printf("Average Turnaround Time : %.2f\n", total_tat / n);
    printf("Average Waiting Time    : %.2f\n", total_wt / n);
}

/* FIFO / FCFS */
void fcfs(Process p[], int n) {
    /* Sort by arrival time */
    for (int i = 0; i < n - 1; i++)
        for (int j = i + 1; j < n; j++)
            if (p[i].arrival > p[j].arrival) {
                Process tmp = p[i]; p[i] = p[j]; p[j] = tmp;
            }

    int time = 0;
    for (int i = 0; i < n; i++) {
        if (time < p[i].arrival) time = p[i].arrival;
        p[i].completion  = time + p[i].burst;
        p[i].turnaround  = p[i].completion - p[i].arrival;
        p[i].waiting     = p[i].turnaround - p[i].burst;
        time             = p[i].completion;
    }

    printf("\n===== FIFO (FCFS) Scheduling =====\n");
    print_table(p, n);
}

int main() {
    int n;
    Process p[MAX_PROC];

    printf("===== FIFO (First-Come First-Served) CPU Scheduling =====\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    input_processes(p, n);
    fcfs(p, n);

    return 0;
}
