// Non-preemptive Priority Scheduling without Arrival Time
// Higher priority value means higher priority (e.g. 10 > 1).
// All processes are assumed to be ready at time 0, so the scheduler
// simply selects the highest-priority process first.
// Once a process starts executing, it runs until completion

#include <stdio.h>
#define MAX 20

// Swap two integers using pointers
void swap(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    int n;
    printf("Enter Number of Processes: ");
    if (scanf("%d", &n) != 1 || n <= 0 || n > MAX)
    {
        printf("Invalid number of processes (1-%d).\n", MAX);
        return 1;
    }

    // b[] : burst times
    // p[] : priority values (larger => higher priority)
    // index[] : process IDs (1..n) kept in parallel with b[] and p[]
    int b[MAX], p[MAX], index[MAX];

    for (int i = 0; i < n; i++)
    {
        printf("Enter Burst Time and Priority Value for Process %d: ", i + 1);
        if (scanf("%d %d", &b[i], &p[i]) != 2)
        {
            printf("Invalid input.\n");
            return 1;
        }
        if (b[i] < 0)
        {
            printf("Burst time must be non-negative.\n");
            return 1;
        }
        index[i] = i + 1; // assign process id
    }

    // Selection-sort style: place highest-priority processes first
    // After this loop, arrays are ordered so p[0] >= p[1] >= ... >= p[n-1]
    // (ties in priority keep the earlier element first).
    for (int i = 0; i < n; i++)
    {
        int best_pr = p[i];
        int best_pos = i;

        // find highest priority in the range [i..n-1]
        for (int j = i; j < n; j++)
        {
            if (p[j] > best_pr) // higher number => higher priority
            {
                best_pr = p[j];
                best_pos = j;
            }
        }

        // swap priority, burst time and index so the highest-priority
        // process moves to position i
        swap(&p[i], &p[best_pos]);
        swap(&b[i], &b[best_pos]);
        swap(&index[i], &index[best_pos]);
    }

    // Now schedule the processes sequentially in the sorted order.
    // t is the current time (start time for the next process).
    // Also compute waiting times and turnaround times for reporting.
    int t = 0;             // current time (starts at 0)
    int wait_time = 0;     // cumulative waiting used while printing
    int wt[MAX], tat[MAX]; // per-process waiting & turnaround
    int total_wt = 0, total_tat = 0;

    printf("\nOrder of process Execution is\n");
    for (int i = 0; i < n; i++)
    {
        printf("P%d is executed from %d to %d\n", index[i], t, t + b[i]);

        // waiting time for this process = time at which it starts
        wt[i] = t;
        // turnaround time = waiting + burst
        tat[i] = wt[i] + b[i];

        total_wt += wt[i];
        total_tat += tat[i];

        // advance current time by the burst of this process
        t += b[i];
    }

    // Print table with per-process details and averages
    printf("\n");
    printf("Process Id\tBurst Time\tWait Time\tTurnAround Time\n");
    for (int i = 0; i < n; i++)
    {
        printf("P%d\t\t%d\t\t%d\t\t%d\n", index[i], b[i], wt[i], tat[i]);
    }

    // averages
    double avg_wt = (double)total_wt / n;
    double avg_tat = (double)total_tat / n;
    printf("\nAverage Waiting Time = %.2lf\n", avg_wt);
    printf("Average Turnaround Time = %.2lf\n", avg_tat);

    return 0;
}