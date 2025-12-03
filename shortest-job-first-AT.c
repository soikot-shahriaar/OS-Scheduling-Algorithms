// Non-preemptive SJF (Shortest Job First) scheduling with arrival times
// This program selects, at each scheduling step, the shortest burst time
// among the processes that have already arrived.

#include <stdio.h>

int main()
{
    int bt[20], at[20], p[20], wt[20], tat[20];
    int i, j, n, total_wt = 0, total_tat = 0;
    int pos, temp;
    float avg_wt, avg_tat;

    // Read number of processes
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0)
    {
        printf("Invalid number of processes.\n");
        return 1;
    }

    // Read arrival times and set process ids
    printf("\nEnter Arrival Time:\n");
    for (i = 0; i < n; i++)
    {
        printf("p%d: ", i + 1);
        scanf("%d", &at[i]);
        p[i] = i + 1; // process ID (1..n)
    }

    // Read burst times
    printf("\nEnter Burst Time:\n");
    for (i = 0; i < n; i++)
    {
        printf("p%d: ", i + 1);
        scanf("%d", &bt[i]);
    }

    // Sort processes by arrival time (stable selection sort)
    // This ensures we consider processes in increasing arrival order.
    for (i = 0; i < n - 1; i++)
    {
        pos = i;
        for (j = i + 1; j < n; j++)
        {
            if (at[j] < at[pos])
                pos = j;
        }
        // swap arrival times
        temp = at[i];
        at[i] = at[pos];
        at[pos] = temp;
        // swap burst times
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;
        // swap process ids
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;
    }

    // Now apply non-preemptive SJF among processes that have arrived.
    // current_time tracks the CPU time as we schedule processes.
    int current_time = at[0]; // start at arrival of first process (after sort)

    for (i = 0; i < n; i++)
    {
        // Find the index (pos) of the process with the smallest burst time
        // among processes with index >= i that have arrival_time <= current_time.
        pos = -1;
        for (j = i; j < n; j++)
        {
            if (at[j] <= current_time) // process has arrived
            {
                if (pos == -1 || bt[j] < bt[pos])
                    pos = j;
            }
        }

        // If no process has arrived yet (CPU idle), jump to next arrival
        if (pos == -1)
        {
            current_time = at[i]; // move time forward to arrival of process at i
            pos = i;              // select that process
        }

        // Move the selected shortest job to position i (swap)
        temp = at[i];
        at[i] = at[pos];
        at[pos] = temp;
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;

        // Calculate waiting time for the scheduled process i
        if (current_time < at[i])
            current_time = at[i];     // if CPU was idle until this arrival
        wt[i] = current_time - at[i]; // waiting time = start_time - arrival_time

        // Advance current time by the burst time of the scheduled process
        current_time += bt[i];
    }

    // Compute turnaround times and totals for averages
    total_wt = 0;
    total_tat = 0;

    printf("\nProcess\tArrival\tBurst\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++)
    {
        tat[i] = bt[i] + wt[i]; // turnaround = burst + waiting
        total_wt += wt[i];      // accumulate waiting
        total_tat += tat[i];    // accumulate turnaround

        printf("p%d\t  %d\t  %d\t  %d\t  %d\n",
               p[i], at[i], bt[i], wt[i], tat[i]);
    }

    // Averages
    avg_wt = (float)total_wt / n;
    avg_tat = (float)total_tat / n;

    printf("\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);

    return 0;
}