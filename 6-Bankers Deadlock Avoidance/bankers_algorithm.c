#include <stdio.h>

#define MAX_PROC 10
#define MAX_RES  10

int n, m; /* n = processes, m = resource types */
int allocation[MAX_PROC][MAX_RES];
int max_need[MAX_PROC][MAX_RES];
int need[MAX_PROC][MAX_RES];
int available[MAX_RES];

void calculate_need() {
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            need[i][j] = max_need[i][j] - allocation[i][j];
}

int is_safe(int safe_seq[]) {
    int work[MAX_RES];
    int finish[MAX_PROC] = {0};
    int count = 0;

    for (int j = 0; j < m; j++)
        work[j] = available[j];

    while (count < n) {
        int found = 0;
        for (int i = 0; i < n; i++) {
            if (!finish[i]) {
                int ok = 1;
                for (int j = 0; j < m; j++)
                    if (need[i][j] > work[j]) { ok = 0; break; }

                if (ok) {
                    for (int j = 0; j < m; j++)
                        work[j] += allocation[i][j];
                    finish[i] = 1;
                    safe_seq[count++] = i;
                    found = 1;
                }
            }
        }
        if (!found) return 0; /* Unsafe state */
    }
    return 1;
}

void request_resources(int pid) {
    int request[MAX_RES];
    printf("\nEnter resource request for Process P%d (%d resources): ", pid, m);
    for (int j = 0; j < m; j++) scanf("%d", &request[j]);

    /* Check if request <= need */
    for (int j = 0; j < m; j++) {
        if (request[j] > need[pid][j]) {
            printf("Error: Request exceeds maximum need!\n");
            return;
        }
        if (request[j] > available[j]) {
            printf("Process P%d must wait. Resources not available.\n", pid);
            return;
        }
    }

    /* Tentatively allocate */
    for (int j = 0; j < m; j++) {
        available[j]       -= request[j];
        allocation[pid][j] += request[j];
        need[pid][j]       -= request[j];
    }

    int safe_seq[MAX_PROC];
    if (is_safe(safe_seq)) {
        printf("Request GRANTED. Safe sequence: ");
        for (int i = 0; i < n; i++) printf("P%d ", safe_seq[i]);
        printf("\n");
    } else {
        /* Rollback */
        printf("Request DENIED. Would lead to unsafe state. Rolling back.\n");
        for (int j = 0; j < m; j++) {
            available[j]       += request[j];
            allocation[pid][j] -= request[j];
            need[pid][j]       += request[j];
        }
    }
}

int main() {
    printf("===== Banker's Algorithm - Deadlock Avoidance =====\n");
    printf("Enter number of processes : "); scanf("%d", &n);
    printf("Enter number of resources : "); scanf("%d", &m);

    printf("\nEnter Allocation Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) scanf("%d", &allocation[i][j]);
    }

    printf("\nEnter Maximum Need Matrix (%d x %d):\n", n, m);
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) scanf("%d", &max_need[i][j]);
    }

    printf("\nEnter Available Resources (%d values): ", m);
    for (int j = 0; j < m; j++) scanf("%d", &available[j]);

    calculate_need();

    /* Print Need Matrix */
    printf("\n--- Need Matrix ---\n");
    for (int i = 0; i < n; i++) {
        printf("P%d: ", i);
        for (int j = 0; j < m; j++) printf("%3d", need[i][j]);
        printf("\n");
    }

    int safe_seq[MAX_PROC];
    if (is_safe(safe_seq)) {
        printf("\nSystem is in a SAFE state.\nSafe sequence: ");
        for (int i = 0; i < n; i++) printf("P%d ", safe_seq[i]);
        printf("\n");
    } else {
        printf("\nSystem is in an UNSAFE state!\n");
    }

    int pid;
    printf("\nEnter process number to make a resource request (-1 to skip): ");
    scanf("%d", &pid);
    if (pid >= 0 && pid < n)
        request_resources(pid);

    return 0;
}
