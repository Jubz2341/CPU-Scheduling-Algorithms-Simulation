#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdlib.h>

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


void sort_processes(Process *processes) {
    for (int i = 0; i < NUM_PROCESSES - 1; i++) {
        for (int j = i + 1; j < NUM_PROCESSES; j++) {
            if ((processes[j].burst_time < processes[i].burst_time) || 
                (processes[j].burst_time == processes[i].burst_time && processes[j].arrival_time < processes[i].arrival_time)) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void *sjn_scheduling(void *arg) {
    Process *processes = (Process *)arg;
sort_processes(processes);

    int time = 0;
    printf("Starting SJN Scheduling...\n");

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

    pthread_t sjn_thread;
    pthread_create(&sjn_thread, NULL, sjn_scheduling, (void *)processes);
    pthread_join(sjn_thread, NULL);

    return 0;
}
