/*
 * Task 1: Process Management and Threading
 * Compile: gcc -Wall task1.c -o task1 -lpthread
 */

#define _XOPEN_SOURCE 500  // Fixes implicit declaration of usleep
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>
#include <string.h>

// ==========================================
// 1. Thread Synchronization & Deadlock Prevention
// ==========================================
pthread_mutex_t lock1 = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t lock2 = PTHREAD_MUTEX_INITIALIZER;
int shared_resource = 0;

/*
 * Deadlock Prevention:
 * Always acquire locks in a strict global order (lock1 -> lock2)
 * across all threads to prevent circular wait conditions.
 */
void* worker_thread(void* arg) {
    long id = (long)arg;
    
    printf("[Thread %ld] Requesting Lock 1...\n", id);
    pthread_mutex_lock(&lock1);
    printf("[Thread %ld] Acquired Lock 1\n", id);
    
    usleep(100000); // Simulate work (100ms)

    printf("[Thread %ld] Requesting Lock 2...\n", id);
    pthread_mutex_lock(&lock2);
    printf("[Thread %ld] Acquired Lock 2\n", id);

    // Critical Section
    shared_resource++;
    printf("[Thread %ld] Safely updated shared resource to: %d\n", id, shared_resource);

    pthread_mutex_unlock(&lock2);
    pthread_mutex_unlock(&lock1);
    printf("[Thread %ld] Released all locks\n", id);

    return NULL;
}

// ==========================================
// 2. Round-Robin Scheduler Simulation
// ==========================================
typedef struct {
    int pid;
    int burst_time;
    int remaining_time;
    int arrival_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
} Process;

void simulate_round_robin(Process proc[], int n, int quantum) {
    printf("\n=== Starting Round-Robin Scheduler Simulation (Quantum = %d) ===\n", quantum);
    int current_time = 0;
    int completed = 0;
    
    while (completed < n) {
        bool done_in_cycle = true;
        
        for (int i = 0; i < n; i++) {
            if (proc[i].remaining_time > 0) {
                done_in_cycle = false;
                
                if (proc[i].remaining_time > quantum) {
                    current_time += quantum;
                    proc[i].remaining_time -= quantum;
                    printf("Time %2d: Process P%d executed for %d units (Remaining: %d)\n",
                           current_time, proc[i].pid, quantum, proc[i].remaining_time);
                } else {
                    current_time += proc[i].remaining_time;
                    proc[i].waiting_time = current_time - proc[i].burst_time - proc[i].arrival_time;
                    proc[i].remaining_time = 0;
                    proc[i].completion_time = current_time;
                    proc[i].turnaround_time = proc[i].completion_time - proc[i].arrival_time;
                    completed++;
                    printf("Time %2d: Process P%d FINISHED execution\n", current_time, proc[i].pid);
                }
            }
        }
        if (done_in_cycle) break;
    }

    printf("\n--- Scheduling Results ---\n");
    printf("PID\tBurst\tWaiting\tTurnaround\n");
    float total_wait = 0, total_tat = 0;
    for (int i = 0; i < n; i++) {
        printf("P%d\t%d\t%d\t%d\n", proc[i].pid, proc[i].burst_time, proc[i].waiting_time, proc[i].turnaround_time);
        total_wait += proc[i].waiting_time;
        total_tat += proc[i].turnaround_time;
    }
    printf("Average Waiting Time: %.2f\n", total_wait / n);
    printf("Average Turnaround Time: %.2f\n", total_tat / n);
}

int main() {
    printf("=== Task 1: Multi-Threading & Synchronization Demo ===\n");
    pthread_t threads[3];

    // Create 3 worker threads
    for (long i = 0; i < 3; i++) {
        if (pthread_create(&threads[i], NULL, worker_thread, (void*)(i + 1)) != 0) {
            perror("Thread creation failed");
            return 1;
        }
    }

    // Wait for worker threads to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    // Process Scheduling Simulation
    Process processes[] = {
        { .pid = 1, .burst_time = 10, .remaining_time = 10, .arrival_time = 0 },
        { .pid = 2, .burst_time = 5,  .remaining_time = 5,  .arrival_time = 0 },
        { .pid = 3, .burst_time = 8,  .remaining_time = 8,  .arrival_time = 0 }
    };
    int n = sizeof(processes) / sizeof(processes[0]);
    int time_quantum = 3;

    simulate_round_robin(processes, n, time_quantum);

    pthread_mutex_destroy(&lock1);
    pthread_mutex_destroy(&lock2);
    return 0;
}
