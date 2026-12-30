# CPU Scheduling Simulator

A C project that compares how operating systems decide which process gets CPU time. Each implementation schedules a set of processes and reports performance metrics.

## Algorithms

| Strategy | How it works |
| --- | --- |
| First Come First Served (FCFS) | Runs processes in arrival order. |
| Shortest Job Next (SJN) | Prioritizes shorter jobs. |
| Round Robin (RR) | Gives processes alternating time slices. |

## Build and run

Requires GCC. From the repository directory:

```bash
gcc fcfs_oghenedore.c -o fcfs
gcc sjn_oghenedore.c -o sjn
gcc rr_oghenedore.c -o rr

./fcfs
./sjn
./rr
```

## Example outputs

### First Come First Served
![FCFS sample output](FCFS.jpeg)

### Shortest Job Next
![SJN sample output](SJN.jpeg)

### Round Robin
![Round Robin sample output](Round%20robin.jpeg)

## What this demonstrates

Process scheduling, algorithm comparison, and operating-system performance trade-offs.


## Demo screenshot

Round Robin scheduling and process timing results.

![CPU Scheduling Algorithms Simulation demo output](01-CPU-Scheduling-Algorithms-Simulation%281%29.png)
