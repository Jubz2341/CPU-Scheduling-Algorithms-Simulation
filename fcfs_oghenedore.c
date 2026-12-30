#include <stdio.h>
#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PROCESSES 4
typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int start_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
} Process;

void *fcfs_scheduling(void *arg) {
    Process *processes = (Process *)arg;

    // Stable sort by arrival time; equal arrivals retain their input order.
    for (int i = 1; i < NUM_PROCESSES; i++) {
        Process current = processes[i];
        int j = i - 1;
        while (j >= 0 && processes[j].arrival_time > current.arrival_time) {
            processes[j + 1] = processes[j]; j--;
        }
        processes[j + 1] = current;
    }
    int time = 0;
    printf("Starting FCFS Scheduling...\n");

    for (int i = 0; i < NUM_PROCESSES; i++) {
        if (time < processes[i].arrival_time) 
            time = processes[i].arrival_time;         
        processes[i].start_time = time;
        printf("Process %d started execution at time %d seconds.\n", processes[i].pid, time);
        time += processes[i].burst_time;
        processes[i].completion_time = time;
        printf("Process %d finished execution at time %d seconds.\n", processes[i].pid, time);
    }

    printf("\nProcess Summary:\n");
    printf("PID\tArrival\tBurst\tStart\tCompletion\tWaiting\tTurnaround\n");
    float total_waiting_time = 0, total_turnaround_time = 0;

    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].waiting_time = processes[i].start_time - processes[i].arrival_time;
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;

        printf("%d\t%d\t%d\t%d\t%d\t\t%d\t%d\n", 
               processes[i].pid, 
               processes[i].arrival_time, 
               processes[i].burst_time, 
               processes[i].start_time, 
               processes[i].completion_time, 
               processes[i].waiting_time, 
               processes[i].turnaround_time);
    }
    printf("\nAverage Waiting Time: %.2f seconds\n", total_waiting_time / NUM_PROCESSES);
    printf("Average Turnaround Time: %.2f seconds\n", total_turnaround_time / NUM_PROCESSES);

    return NULL;
}

int main() {
    Process processes[NUM_PROCESSES] = {
        {1, 0, 5, 0, 0, 0, 0},
        {2, 1, 3, 0, 0, 0, 0},
        {3, 2, 8, 0, 0, 0, 0},
        {4, 3, 6, 0, 0, 0, 0}
    };

    pthread_t fcfs_thread;
    pthread_create(&fcfs_thread, NULL, fcfs_scheduling, (void *)processes);
    pthread_join(fcfs_thread, NULL);

    return 0;
}
