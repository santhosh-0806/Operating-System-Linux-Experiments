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

/* Optimal Page Replacement */
void optimal(int pages[], int np, int nf) {
    int frames[MAX_FRAMES];
    for (int i = 0; i < nf; i++) frames[i] = -1;

    page_faults = 0;
    printf("\n===== Optimal Page Replacement =====\n");
    printf("%-8s | %-20s | %s\n", "Page", "Frames", "Fault?");
    printf("---------------------------------------------\n");

    for (int i = 0; i < np; i++) {
        int page = pages[i];
        int found = 0, empty = -1;

        for (int j = 0; j < nf; j++) {
            if (frames[j] == page) { found = 1; break; }
            if (frames[j] == -1)   { empty = j; }
        }

        if (!found) {
            page_faults++;
            if (empty != -1) {
                frames[empty] = page;
            } else {
                /* Find page used furthest in future */
                int farthest = -1, replace = 0;
                for (int j = 0; j < nf; j++) {
                    int next_use = np; /* If not used again */
                    for (int k = i + 1; k < np; k++) {
                        if (pages[k] == frames[j]) { next_use = k; break; }
                    }
                    if (next_use > farthest) { farthest = next_use; replace = j; }
                }
                frames[replace] = page;
            }
        }

        printf("%-8d | ", page);
        display_frames(frames, nf);
        printf("   | %s\n", found ? "  " : "FAULT");
    }
    printf("\nTotal Page Faults (Optimal): %d\n", page_faults);
}

int main() {
    int pages[MAX_PAGES], np, nf;

    printf("===== Optimal Page Replacement Algorithm =====\n");
    printf("Enter number of frames : "); scanf("%d", &nf);
    printf("Enter number of pages  : "); scanf("%d", &np);
    printf("Enter page reference string: ");
    for (int i = 0; i < np; i++) scanf("%d", &pages[i]);

    optimal(pages, np, nf);
    return 0;
}
