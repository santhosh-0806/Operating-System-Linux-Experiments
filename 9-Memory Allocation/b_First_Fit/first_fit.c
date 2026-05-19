#include <stdio.h>
#define MAX_BLOCKS 20
#define MAX_PROC   10

int memory[MAX_BLOCKS];
int process[MAX_PROC];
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

/* First Fit */
void first_fit(int np, int nb) {
    int block_copy[MAX_BLOCKS];
    for (int i = 0; i < nb; i++) block_copy[i] = memory[i];
    reset_allocation(np);

    for (int i = 0; i < np; i++) {
        for (int j = 0; j < nb; j++) {
            if (block_copy[j] >= process[i]) {
                allocation[i] = j;
                block_copy[j] -= process[i];
                break;
            }
        }
    }

    printf("\n===== First Fit Allocation =====");
    print_result(np, nb);
}

int main() {
    int nb, np;

    printf("===== First Fit Memory Allocation =====\n");
    printf("Enter number of memory blocks   : "); scanf("%d", &nb);
    printf("Enter sizes of %d blocks         : ", nb);
    for (int i = 0; i < nb; i++) scanf("%d", &memory[i]);

    printf("Enter number of processes       : "); scanf("%d", &np);
    printf("Enter sizes of %d processes      : ", np);
    for (int i = 0; i < np; i++) scanf("%d", &process[i]);

    first_fit(np, nb);

    return 0;
}
