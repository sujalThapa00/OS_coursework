/*
 * Task 2: Memory Management Simulation
 * Compile: gcc -Wall task2.c -o task2
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_FRAMES 10
#define MAX_PAGES 100

typedef struct {
    int page_number;
    int last_used_time;
} Frame;

void print_frames(Frame frames[], int frame_count) {
    printf("[ ");
    for (int i = 0; i < frame_count; i++) {
        if (frames[i].page_number == -1)
            printf("- ");
        else
            printf("%d ", frames[i].page_number);
    }
    printf("]\n");
}

// 1. First-In, First-Out (FIFO) Simulation
void simulate_fifo(int pages[], int num_pages, int num_frames) {
    printf("\n=== FIFO Page Replacement Simulation (%d Frames) ===\n", num_frames);
    Frame frames[MAX_FRAMES];
    for (int i = 0; i < num_frames; i++) frames[i].page_number = -1;

    int page_faults = 0, page_hits = 0;
    int next_replace_idx = 0;

    for (int i = 0; i < num_pages; i++) {
        int current_page = pages[i];
        bool hit = false;

        for (int j = 0; j < num_frames; j++) {
            if (frames[j].page_number == current_page) {
                hit = true;
                page_hits++;
                break;
            }
        }

        if (!hit) {
            page_faults++;
            frames[next_replace_idx].page_number = current_page;
            next_replace_idx = (next_replace_idx + 1) % num_frames;
            printf("Page %2d -> Fault! Frames: ", current_page);
        } else {
            printf("Page %2d -> Hit!   Frames: ", current_page);
        }
        print_frames(frames, num_frames);
    }

    printf("\nFIFO Summary:\nTotal Accesses: %d\nPage Hits: %d\nPage Faults: %d\nHit Ratio: %.2f%%\n",
           num_pages, page_hits, page_faults, ((float)page_hits / num_pages) * 100);
}

// 2. Least Recently Used (LRU) Simulation
void simulate_lru(int pages[], int num_pages, int num_frames) {
    printf("\n=== LRU Page Replacement Simulation (%d Frames) ===\n", num_frames);
    Frame frames[MAX_FRAMES];
    for (int i = 0; i < num_frames; i++) {
        frames[i].page_number = -1;
        frames[i].last_used_time = -1;
    }

    int page_faults = 0, page_hits = 0;

    for (int time = 0; time < num_pages; time++) {
        int current_page = pages[time];
        bool hit = false;

        for (int j = 0; j < num_frames; j++) {
            if (frames[j].page_number == current_page) {
                hit = true;
                page_hits++;
                frames[j].last_used_time = time;
                break;
            }
        }

        if (!hit) {
            page_faults++;
            int lru_index = 0;
            int min_time = frames[0].last_used_time;

            for (int j = 1; j < num_frames; j++) {
                if (frames[j].last_used_time < min_time) {
                    min_time = frames[j].last_used_time;
                    lru_index = j;
                }
            }

            frames[lru_index].page_number = current_page;
            frames[lru_index].last_used_time = time;
            printf("Page %2d -> Fault! Frames: ", current_page);
        } else {
            printf("Page %2d -> Hit!   Frames: ", current_page);
        }
        print_frames(frames, num_frames);
    }

    printf("\nLRU Summary:\nTotal Accesses: %d\nPage Hits: %d\nPage Faults: %d\nHit Ratio: %.2f%%\n",
           num_pages, page_hits, page_faults, ((float)page_hits / num_pages) * 100);
}

int main() {
    int reference_string[] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3, 2, 1, 2, 0, 1, 7, 0, 1};
    int num_pages = sizeof(reference_string) / sizeof(reference_string[0]);
    int num_frames = 3;

    printf("=== Task 2: Paging & Memory Replacement Simulator ===\n");
    printf("Configured Page Size: 4 KB\nTotal Reference Stream Length: %d\n", num_pages);

    simulate_fifo(reference_string, num_pages, num_frames);
    simulate_lru(reference_string, num_pages, num_frames);

    return 0;
}
