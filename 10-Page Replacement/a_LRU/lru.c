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

/* LRU Page Replacement */
void lru(int pages[], int np, int nf) {
    int frames[MAX_FRAMES], last_used[MAX_FRAMES];
    for (int i = 0; i < nf; i++) { frames[i] = -1; last_used[i] = 0; }

    page_faults = 0;
    printf("\n===== LRU Page Replacement =====\n");
    printf("%-8s | %-20s | %s\n", "Page", "Frames", "Fault?");
    printf("---------------------------------------------\n");

    for (int i = 0; i < np; i++) {
        int page = pages[i];
        int found = 0, empty = -1, lru_idx = 0;

        for (int j = 0; j < nf; j++) {
            if (frames[j] == page) { found = 1; last_used[j] = i; break; }
            if (frames[j] == -1)   { empty = j; }
        }

        if (!found) {
            page_faults++;
            if (empty != -1) {
                frames[empty]    = page;
                last_used[empty] = i;
            } else {
                /* Find LRU frame */
                for (int j = 1; j < nf; j++)
                    if (last_used[j] < last_used[lru_idx]) lru_idx = j;
                frames[lru_idx]    = page;
                last_used[lru_idx] = i;
            }
        }

        printf("%-8d | ", page);
        display_frames(frames, nf);
        printf("   | %s\n", found ? "  " : "FAULT");
    }
    printf("\nTotal Page Faults (LRU): %d\n", page_faults);
}

int main() {
    int pages[MAX_PAGES], np, nf;

    printf("===== LRU Page Replacement Algorithm =====\n");
    printf("Enter number of frames : "); scanf("%d", &nf);
    printf("Enter number of pages  : "); scanf("%d", &np);
    printf("Enter page reference string: ");
    for (int i = 0; i < np; i++) scanf("%d", &pages[i]);

    lru(pages, np, nf);
    return 0;
}
