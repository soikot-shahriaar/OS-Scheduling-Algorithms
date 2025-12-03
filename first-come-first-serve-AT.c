// FCFS (First Come First Serve) Scheduling with Arrival Time

#include <stdio.h>

int main()
{
    // Arrays to store process ID, arrival time, burst time,
    // waiting time and turnaround time
    int pid[20], at[20], bt[20], wt[20], tat[20];
    int n;

    // Taking user input
    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter process IDs: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &pid[i]);

    printf("Enter arrival times: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &at[i]);

    printf("Enter burst times: ");
    for (int i = 0; i < n; i++)
        scanf("%d", &bt[i]);

    // Sorting processes by arrival time (FCFS rule)
    // Sort AT and rearrange PID and BT accordingly
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            // If arrival time of process j is earlier, swap them
            if (at[i] > at[j])
            {
                int temp;

                // Swap arrival time
                temp = at[i];
                at[i] = at[j];
                at[j] = temp;

                // Swap burst time
                temp = bt[i];
                bt[i] = bt[j];
                bt[j] = temp;

                // Swap process ID
                temp = pid[i];
                pid[i] = pid[j];
                pid[j] = temp;
            }
        }
    }

    // Calculating waiting time
    wt[0] = 0; // First process never waits

    // current_time tracks the CPU time till now
    int current_time = at[0] + bt[0];

    for (int i = 1; i < n; i++)
    {
        // If CPU becomes idle, move time forward to arrival of next process
        if (current_time < at[i])
            current_time = at[i];

        // Waiting time = time CPU has already run - arrival time
        wt[i] = current_time - at[i];

        // After executing this process, increase current time
        current_time += bt[i];
    }

    // Calculating turnaround time
    // TAT = WT + BT
    for (int i = 0; i < n; i++)
        tat[i] = wt[i] + bt[i];

    // Printing results
    printf("\nProcess ID\tArrival Time\tBurst Time\tWaiting Time\tTurnAround Time\n");

    float totalWT = 0, totalTAT = 0;

    for (int i = 0; i < n; i++)
    {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n",
               pid[i], at[i], bt[i], wt[i], tat[i]);

        totalWT += wt[i];
        totalTAT += tat[i];
    }

    // Printing average values
    printf("\nAverage Waiting Time = %.2f", totalWT / n);
    printf("\nAverage Turnaround Time = %.2f\n", totalTAT / n);

    return 0;
}