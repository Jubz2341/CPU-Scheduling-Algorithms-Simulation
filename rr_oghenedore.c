#include <stdio.h>
#include <pthread.h>
#include <unistd.h>
#include <stdbool.h>

#define NUM_PROCESSES 4
#define TIME_QUANTUM 3

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int start_time;
    int completion_time;
    int waiting_time;
    int turnaround_time;
} Process;

void *rr_scheduling(void *arg) {
    Process *processes = (Process *)arg;
    int time = 0, completed = 0;
    bool first_execution[NUM_PROCESSES] = {false};
    
    printf("Starting Round Robin Scheduling...\n");
    printf("Time Quantum = %d\n", TIME_QUANTUM);
    int queue[NUM_PROCESSES], head = 0, tail = 0, count = 0;
    bool admitted[NUM_PROCESSES] = {false};
    while (completed < NUM_PROCESSES) {
        for (int i = 0; i < NUM_PROCESSES; i++) {
            if (!admitted[i] && processes[i].arrival_time <= time) {
                queue[tail] = i; tail = (tail + 1) % NUM_PROCESSES;
                count++; admitted[i] = true;
            }
        }
        if (count == 0) { time++; continue; }
        int i = queue[head]; head = (head + 1) % NUM_PROCESSES; count--;
        if (!first_execution[i]) {
            processes[i].start_time = time; first_execution[i] = true;
        }
        int exec_time = processes[i].remaining_time > TIME_QUANTUM
            ? TIME_QUANTUM : processes[i].remaining_time;
        printf("Process %d executing for %d seconds at time %d.\n", processes[i].pid, exec_time, time);
        time += exec_time; processes[i].remaining_time -= exec_time;
        // Admit jobs arriving during this time slice, in arrival order.
        for (;;) {
            int next = -1;
            for (int j = 0; j < NUM_PROCESSES; j++)
                if (!admitted[j] && processes[j].arrival_time <= time &&
                    (next == -1 || processes[j].arrival_time < processes[next].arrival_time)) next = j;
            if (next == -1) break;
            queue[tail] = next; tail = (tail + 1) % NUM_PROCESSES;
            count++; admitted[next] = true;
        }
        if (processes[i].remaining_time == 0) {
            processes[i].completion_time = time; completed++;
            printf("Process %d finished execution at time %d.\n", processes[i].pid, time);
        } else {
            queue[tail] = i; tail = (tail + 1) % NUM_PROCESSES; count++;
        }
    }

    printf("\nProcess Summary:\n");
    printf("PID\tArrival\tBurst\tStart\tCompletion\tWaiting\tTurnaround\n");
    float total_waiting_time = 0, total_turnaround_time = 0;

    for (int i = 0; i < NUM_PROCESSES; i++) {
        processes[i].turnaround_time = processes[i].completion_time - processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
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
        {1, 0, 5, 5, 0, 0, 0, 0},
        {2, 1, 3, 3, 0, 0, 0, 0},
        {3, 2, 8, 8, 0, 0, 0, 0},
        {4, 3, 6, 6, 0, 0, 0, 0}
    };
    for (int i =0; i < NUM_PROCESSES; i++) {
	   processes[i].remaining_time = processes[i].burst_time;
	}	

    pthread_t rr_thread;
    pthread_create(&rr_thread, NULL, rr_scheduling, (void *)processes);
    pthread_join(rr_thread, NULL);

    return 0;
}
