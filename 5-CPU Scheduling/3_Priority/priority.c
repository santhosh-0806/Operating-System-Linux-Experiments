#include <stdio.h>
#include <limits.h>

#define MAX_PROC 10

typedef struct {
    int pid;
    int arrival;
    int burst;
    int priority;   /* Lower number = Higher priority */
    int completion;
    int turnaround;
    int waiting;
    int done;
} Process;

void input_processes(Process p[], int n) {
    for (int i = 0; i < n; i++) {
        p[i].pid  = i + 1;
        p[i].done = 0;
        printf("Process P%d - Arrival Time: ", i + 1);
        scanf("%d", &p[i].arrival);
        printf("Process P%d - Burst Time  : ", i + 1);
        scanf("%d", &p[i].burst);
        printf("Process P%d - Priority    : ", i + 1);
        scanf("%d", &p[i].priority);
    }
}

void print_table(Process p[], int n) {
    float total_tat = 0, total_wt = 0;
    printf("\n%-5s %-10s %-10s %-10s %-12s %-12s %-10s\n",
           "PID", "Arrival", "Burst", "Priority", "Completion", "Turnaround", "Waiting");
    printf("----------------------------------------------------------------------\n");
    for (int i = 0; i < n; i++) {
        printf("P%-4d %-10d %-10d %-10d %-12d %-12d %-10d\n",
               p[i].pid, p[i].arrival, p[i].burst, p[i].priority,
               p[i].completion, p[i].turnaround, p[i].waiting);
        total_tat += p[i].turnaround;
        total_wt  += p[i].waiting;
    }
    printf("----------------------------------------------------------------------\n");
    printf("Average Turnaround Time : %.2f\n", total_tat / n);
    printf("Average Waiting Time    : %.2f\n", total_wt / n);
}

/* Non-preemptive Priority Scheduling (lower number = higher priority) */
void priority_scheduling(Process p[], int n) {
    int completed = 0, time = 0;

    while (completed < n) {
        int idx = -1, min_prio = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!p[i].done && p[i].arrival <= time && p[i].priority < min_prio) {
                min_prio = p[i].priority;
                idx = i;
            }
        }

        if (idx == -1) { time++; continue; }

        time              += p[idx].burst;
        p[idx].completion  = time;
        p[idx].turnaround  = time - p[idx].arrival;
        p[idx].waiting     = p[idx].turnaround - p[idx].burst;
        p[idx].done        = 1;
        completed++;
    }

    printf("\n===== Priority Scheduling Results =====\n");
    print_table(p, n);
}

int main() {
    int n;
    Process p[MAX_PROC];

    printf("===== Priority CPU Scheduling (Non-Preemptive) =====\n");
    printf("(Lower priority number = Higher priority)\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);

    input_processes(p, n);
    priority_scheduling(p, n);

    return 0;
}
