# OS Scheduling Algorithms

A collection of CPU scheduling algorithm implementations in C, demonstrating fundamental operating system concepts.

## Algorithms Implemented

This repository contains implementations of three classic CPU scheduling algorithms, each with two variants:

### First Come First Served (FCFS)
- **first-come-first-serve.c**: Basic FCFS without arrival time consideration
- **first-come-first-serve-AT.c**: FCFS with arrival time consideration

### Priority Scheduling
- **priority-scheduling.c**: Basic priority scheduling without arrival time
- **priority-scheduling-AT.c**: Priority scheduling with arrival time consideration

### Shortest Job First (SJF)
- **shortest-job-first.c**: Basic SJF without arrival time
- **shortest-job-first-AT.c**: SJF with arrival time consideration

## Features

- Interactive user input for process details
- Calculation of waiting time and turnaround time for each process
- Tabular output display
- Average waiting time and turnaround time computation
- Well-commented code for educational purposes

## Usage

Each program can be compiled and run using a C compiler:

```bash
gcc first-come-first-serve.c -o fcfs
./fcfs
```

The programs will prompt for:
- Number of processes
- Process IDs
- Burst times
- Arrival times (for AT variants)
- Priority values (for priority scheduling variants)

## Educational Purpose

This repository serves as a learning resource for understanding CPU scheduling algorithms, which are fundamental concepts in operating system design. Each implementation includes detailed comments explaining the algorithm logic and calculations.
