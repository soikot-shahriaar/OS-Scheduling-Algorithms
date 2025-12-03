// Non-preemptive SJF scheduling WITHOUT arrival times.
// All processes are assumed available at time 0, so we simply
// sort by burst time and compute waiting/turnaround times.

#include <stdio.h>

int main()
{
    int bt[20];  // burst times
    int p[20];   // process IDs (1..n)
    int wt[20];  // waiting times
    int tat[20]; // turnaround times
    int i, j, n, total = 0, totalT = 0;
    int pos, temp;
    float avg_wt, avg_tat;

    // Read number of processes
    printf("Enter number of processes: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > 20)
    {
        printf("Invalid number of processes (1-20).\n");
        return 1;
    }

    // Read burst times and set PIDs
    printf("\nEnter Burst Time:\n");
    for (i = 0; i < n; i++)
    {
        printf("p%d: ", i + 1);
        if (scanf("%d", &bt[i]) != 1 || bt[i] < 0)
        {
            printf("Invalid burst time.\n");
            return 1;
        }
        p[i] = i + 1; // assign process ID
    }

    // Sort processes by burst time (selection sort)
    // After this, bt[] and p[] are ordered from smallest to largest burst.
    for (i = 0; i < n - 1; i++)
    {
        pos = i;
        for (j = i + 1; j < n; j++)
        {
            if (bt[j] < bt[pos])
                pos = j;
        }
        // swap burst times
        temp = bt[i];
        bt[i] = bt[pos];
        bt[pos] = temp;
        // swap process IDs so they follow burst times
        temp = p[i];
        p[i] = p[pos];
        p[pos] = temp;
    }

    // Calculate waiting times
    // wt[0] = 0 (first process starts immediately),
    // wt[i] = sum of burst times of all previous (0..i-1)
    wt[0] = 0;
    total = 0; // will accumulate total waiting time
    for (i = 1; i < n; i++)
    {
        wt[i] = 0;
        for (j = 0; j < i; j++)
            wt[i] += bt[j]; // add previous bursts
        total += wt[i];
    }
    avg_wt = (float)total / n; // average waiting time

    // Calculate turnaround times (TAT = BT + WT) and print table
    printf("\nProcess\t Burst Time\t Waiting Time\t Turnaround Time");
    totalT = 0;
    for (i = 0; i < n; i++)
    {
        tat[i] = bt[i] + wt[i]; // turnaround time
        totalT += tat[i];
        printf("\np%d\t\t %d\t\t %d\t\t %d", p[i], bt[i], wt[i], tat[i]);
    }

    avg_tat = (float)totalT / n; // average turnaround time
    printf("\n\nAverage Waiting Time = %.2f", avg_wt);
    printf("\nAverage Turnaround Time = %.2f\n", avg_tat);

    return 0;
}