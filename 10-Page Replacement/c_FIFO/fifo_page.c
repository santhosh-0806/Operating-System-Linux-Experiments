#include <stdio.h>
#define MAX_FRAMES 10
#define MAX_PAGES  30

int page_faults = 0;

void display_frames(int frames[], int n) {
    for (int i = 0; i < n; i++) {
        if (frames[i] == -1) printf("  -");
        else printf(" %2d", frames[i]);
    }
}

/* FIFO Page Replacement */
void fifo(int pages[], int np, int nf) {
    int frames[MAX_FRAMES];
    for (int i = 0; i < nf; i++) frames[i] = -1;

    page_faults = 0;
    int next_replace = 0; /* Pointer to oldest frame */

    printf("\n===== FIFO Page Replacement =====\n");
    printf("%-8s | %-20s | %s\n", "Page", "Frames", "Fault?");
    printf("---------------------------------------------\n");

    for (int i = 0; i < np; i++) {
        int page = pages[i];
        int found = 0;

        for (int j = 0; j < nf; j++)
            if (frames[j] == page) { found = 1; break; }

        if (!found) {
            page_faults++;
            frames[next_replace] = page;
            next_replace = (next_replace + 1) % nf;
        }

        printf("%-8d | ", page);
        display_frames(frames, nf);
        printf("   | %s\n", found ? "  " : "FAULT");
    }
    printf("\nTotal Page Faults (FIFO): %d\n", page_faults);
}

int main() {
    int pages[MAX_PAGES], np, nf;

    printf("===== FIFO Page Replacement Algorithm =====\n");
    printf("Enter number of frames : "); scanf("%d", &nf);
    printf("Enter number of pages  : "); scanf("%d", &np);
    printf("Enter page reference string: ");
    for (int i = 0; i < np; i++) scanf("%d", &pages[i]);

    fifo(pages, np, nf);
    return 0;
}
