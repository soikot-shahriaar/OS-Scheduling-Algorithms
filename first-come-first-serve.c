// FCFS (First Come First Serve) CPU Scheduling WITHOUT arrival time
// This means processes come in the order they are given.

#include <stdio.h>

int main()
{
    int pid[15]; // Process IDs
    int bt[15];  // Burst times
    int n;       // Number of processes

    // Taking User Input
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter process ID of all the processes: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &pid[i]);

    printf("Enter burst time of all the processes: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &bt[i]);

    // Calculating Waiting Time
    int wt[n]; // Array to store waiting time of each process
    wt[0] = 0; // First process has zero waiting time

    // Waiting time for each process:
    // wt[i] = bt[i-1] + wt[i-1]
    for (int i = 1; i < n; i++)
    {
        wt[i] = bt[i - 1] + wt[i - 1];
        // Each new process waits for:
        // (burst time of previous process + its waiting time)
    }

    // Output Table Header
    printf("Process ID\tBurst Time\tWaiting Time\tTurnAround Time\n");

    float twt = 0.0;  // total waiting time
    float ttat = 0.0; // total turnaround time

    // Printing All Process Details
    for (int i = 0; i < n; i++)
    {
        printf("%d\t\t", pid[i]);
        printf("%d\t\t", bt[i]);
        printf("%d\t\t", wt[i]);

        // Turnaround Time = Burst Time + Waiting Time
        int tat = bt[i] + wt[i];
        printf("%d\t\t", tat);

        printf("\n");

        // Add to totals for averaging later
        twt += wt[i];
        ttat += tat;
    }

    // Calculating Averages
    float awt = twt / n;  // Average Waiting Time
    float att = ttat / n; // Average Turnaround Time

    printf("Avg. waiting time = %f\n", awt);
    printf("Avg. turnaround time = %f", att);

    return 0;
}