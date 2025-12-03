// Non-preemptive Priority Scheduling with Arrival Time
// Higher priority value means higher priority (e.g. 10 > 1).
// When CPU is idle, scheduler jumps to next arrival.

#include <stdio.h>

int main()
{
    int bt[20], at[20], pr[20], p[20], wt[20], tat[20];
    int i, j, n, pos, temp;
    int total_wt = 0, total_tat = 0;
    float avg_wt, avg_tat;

    // Input number of processes
    printf("Enter number of processes (1-20): ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 20)
    {
        printf("Invalid number of processes.\n");
        return 1;
    }

    // Read arrival time, burst time and priority for each process
    printf("\nEnter ArrivalTime BurstTime Priority for each process (e.g. \"0 5 3\"):\n");
    for (i = 0; i < n; i++)
    {
        printf("p%d: ", i + 1);
        if (scanf("%d %d %d", &at[i], &bt[i], &pr[i]) != 3)
        {
            printf("Invalid input. Please enter three integers.\n");
            return 1;
        }
        if (bt[i] < 0)
        {
            printf("Burst time must be non-negative.\n");
            return 1;
        }
        p[i] = i + 1; // store process id
        wt[i] = 0;    // initialize waiting time
    }

    // Sort processes by arrival time first.
    // If arrival times are equal, put higher priority first.
    for (i = 0; i < n - 1; i++)
    {
        pos = i;
        for (j = i + 1; j < n; j++)
        {
            if (at[j] < at[pos])
                pos = j;
            else if (at[j] == at[pos])
            {
                if (pr[j] > pr[pos]) // higher pr value => higher priority
                    pos = j;
            }
        }
        // swap arrival time
        temp = at[i];
        at[i] = at[pos];
        at[pos] = temp;
        // swap burst time
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;
        // swap priority
        temp = pr[i];
        pr[i] = pr[pos];
        pr[pos] = temp;
        // swap process id
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;
    }

    // Now apply non-preemptive Priority scheduling among arrived processes.
    // At each step choose the highest priority (largest pr[]) among arrived processes.
    int current_time = at[0]; // start from first arrival (after sort)
    for (i = 0; i < n; i++)
    {
        // find index of highest priority among processes with index >= i and at[] <= current_time
        pos = -1;
        for (j = i; j < n; j++)
        {
            if (at[j] <= current_time)
            {
                if (pos == -1 || pr[j] > pr[pos])
                    pos = j;
            }
        }

        // if no process has arrived yet, jump to next arrival
        if (pos == -1)
        {
            current_time = at[i];
            pos = i;
        }

        // swap selected process to position i
        temp = at[i];
        at[i] = at[pos];
        at[pos] = temp;
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;
        temp = pr[i];
        pr[i] = pr[pos];
        pr[pos] = temp;
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;

        // compute waiting time for process at position i
        if (current_time < at[i])
            current_time = at[i]; // CPU was idle until this arrival
        wt[i] = current_time - at[i];
        current_time += bt[i]; // process runs to completion (non-preemptive)
    }

    // Calculating turnaround times, totals and printing results
    printf("\nProcess\tArrival\tBurst\tPriority\tWaiting\tTurnaround\n");
    for (i = 0; i < n; i++)
    {
        tat[i] = bt[i] + wt[i];
        total_wt += wt[i];
        total_tat += tat[i];
        printf("p%d\t  %d\t  %d\t  %d\t\t %d\t  %d\n", p[i], at[i], bt[i], pr[i], wt[i], tat[i]);
    }

    avg_wt = (float)total_wt / n;
    avg_tat = (float)total_tat / n;
    printf("\nAverage Waiting Time = %.2f\n", avg_wt);
    printf("Average Turnaround Time = %.2f\n", avg_tat);

    return 0;
}