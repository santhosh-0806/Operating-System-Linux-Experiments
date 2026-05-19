#include <stdio.h>
#include <string.h>

#define MAX_PROC 10
#define MAX_TIME 200

typedef struct {
    int pid;
    int arrival;
    int burst;
    int remaining;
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
        p[i].remaining = p[i].burst;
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

void round_robin(Process p[], int n, int quantum) {
    int time = 0, completed = 0;
    int queue[MAX_TIME], front = 0, rear = 0;
    int in_queue[MAX_PROC] = {0};

    /* Enqueue processes that arrive at time 0 */
    for (int i = 0; i < n; i++) {
        if (p[i].arrival == 0) {
            queue[rear++] = i;
            in_queue[i] = 1;
        }
    }

    printf("\nGantt Chart:\n|");

    while (completed < n) {
        if (front == rear) { time++; continue; }

        int idx = queue[front++];
        int exec = (p[idx].remaining < quantum) ? p[idx].remaining : quantum;

        printf(" P%d(%d-%d) |", p[idx].pid, time, time + exec);

        p[idx].remaining -= exec;
        time += exec;

        /* Enqueue newly arrived processes */
        for (int i = 0; i < n; i++) {
            if (!in_queue[i] && p[i].arrival <= time) {
                queue[rear++] = i;
                in_queue[i] = 1;
            }
        }

        if (p[idx].remaining == 0) {
            p[idx].completion = time;
            p[idx].turnaround = time - p[idx].arrival;
            p[idx].waiting    = p[idx].turnaround - p[idx].burst;
            p[idx].done       = 1;
            completed++;
        } else {
            queue[rear++] = idx;
        }
    }
    printf("\n");
}

int main() {
    int n, quantum;
    Process p[MAX_PROC];

    printf("===== Round Robin CPU Scheduling =====\n");
    printf("Enter number of processes: ");
    scanf("%d", &n);
    input_processes(p, n);

    printf("Enter Time Quantum: ");
    scanf("%d", &quantum);

    round_robin(p, n, quantum);

    printf("\n===== Round Robin Results =====\n");
    print_table(p, n);

    return 0;
}
