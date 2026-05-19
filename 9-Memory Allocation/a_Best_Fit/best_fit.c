#include <stdio.h>
#define MAX_BLOCKS 20
#define MAX_PROC   10

int memory[MAX_BLOCKS];  /* Block sizes */
int process[MAX_PROC];   /* Process sizes */
int allocation[MAX_PROC];

void reset_allocation(int n) {
    for (int i = 0; i < n; i++) allocation[i] = -1;
}

void print_result(int np, int nb) {
    printf("\n%-12s %-14s %-10s\n", "Process", "Size", "Block No.");
    printf("-------------------------------\n");
    for (int i = 0; i < np; i++) {
        if (allocation[i] != -1)
            printf("P%-11d %-14d %d\n", i + 1, process[i], allocation[i] + 1);
        else
            printf("P%-11d %-14d Not Allocated\n", i + 1, process[i]);
    }
}

/* Best Fit */
void best_fit(int np, int nb) {
    int block_copy[MAX_BLOCKS];
    for (int i = 0; i < nb; i++) block_copy[i] = memory[i];
    reset_allocation(np);

    for (int i = 0; i < np; i++) {
        int best = -1;
        for (int j = 0; j < nb; j++) {
            if (block_copy[j] >= process[i]) {
                if (best == -1 || block_copy[j] < block_copy[best])
                    best = j;
            }
        }
        if (best != -1) {
            allocation[i] = best;
            block_copy[best] -= process[i];
        }
    }

    printf("\n===== Best Fit Allocation =====");
    print_result(np, nb);
}

int main() {
    int nb, np;

    printf("===== Best Fit Memory Allocation =====\n");
    printf("Enter number of memory blocks   : "); scanf("%d", &nb);
    printf("Enter sizes of %d blocks         : ", nb);
    for (int i = 0; i < nb; i++) scanf("%d", &memory[i]);

    printf("Enter number of processes       : "); scanf("%d", &np);
    printf("Enter sizes of %d processes      : ", np);
    for (int i = 0; i < np; i++) scanf("%d", &process[i]);

    best_fit(np, nb);

    return 0;
}
