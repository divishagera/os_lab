#include <stdio.h>

int main() {
    int pid[15]; // Process IDs
    int bt[15];  // Burst times
    int n;

    printf("Enter the number of processes: ");
    scanf("%d", &n);

    printf("Enter process ID of all the processes: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &pid[i]);
    }

    printf("Enter burst time of all the processes: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &bt[i]);
    }

    int wt[n]; // Waiting times
    wt[0] = 0; // Waiting time for the first process is 0
    for (int i = 1; i < n; i++) {
        wt[i] = bt[i - 1] + wt[i - 1];
    }

    printf("Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    float twt = 0.0; // Total waiting time
    float tat = 0.0; // Total turnaround time

    for (int i = 0; i < n; i++) {
        int turnaround = bt[i] + wt[i];
        printf("%d\t\t%d\t\t%d\t\t%d\n", pid[i], bt[i], wt[i], turnaround);
        twt += wt[i];
        tat += turnaround;
    }

    float awt = twt / n;
    float att = tat / n;
    printf("Avg. waiting time = %.2f\n", awt);
    printf("Avg. turnaround time = %.2f\n", att);

    return 0;
}
