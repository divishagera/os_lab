#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    vector<int> at(n), bt(n), rem(n), ct(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter arrival time and burst time for process " << i + 1 << ": ";
        cin >> at[i] >> bt[i];
        rem[i] = bt[i];
    }

    int time = 0, done = 0;
    while (done < n) {
        // pick the arrived process with the shortest remaining time
        int s = -1;
        for (int i = 0; i < n; i++)
            if (rem[i] > 0 && at[i] <= time && (s == -1 || rem[i] < rem[s]))
                s = i;

        time++;   // run for one time unit (or stay idle)
        if (s != -1 && --rem[s] == 0) {
            ct[s] = time;   // completion time
            done++;
        }
    }

    float totalWT = 0, totalTAT = 0;
    cout << "\nProcess\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for (int i = 0; i < n; i++) {
        int tat = ct[i] - at[i];
        int wt = tat - bt[i];
        totalWT += wt;
        totalTAT += tat;
        cout << i + 1 << "\t\t" << at[i] << "\t\t" << bt[i] << "\t\t" << wt << "\t\t" << tat << "\n";
    }

    cout << fixed << setprecision(2);
    cout << "The Average Waiting Time: " << totalWT / n << "\n";
    cout << "The Average Turnaround Time: " << totalTAT / n << "\n";
    return 0;
}
