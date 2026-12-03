#include <iostream>
#include <iomanip>
#include <vector>
using namespace std;

int main() {
    int n;
    cout << "Enter the number of processes: ";
    cin >> n;

    vector<int> pid(n), bt(n);
    cout << "Enter process ID of all the processes: ";
    for (int i = 0; i < n; i++) cin >> pid[i];
    cout << "Enter burst time of all the processes: ";
    for (int i = 0; i < n; i++) cin >> bt[i];

    float totalWT = 0, totalTAT = 0;
    int wt = 0;   // first process waits 0

    cout << "Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n";
    for (int i = 0; i < n; i++) {
        int tat = wt + bt[i];
        cout << pid[i] << "\t\t" << bt[i] << "\t\t" << wt << "\t\t" << tat << "\n";
        totalWT += wt;
        totalTAT += tat;
        wt += bt[i];   // next process waits for all before it
    }

    cout << fixed << setprecision(2);
    cout << "Avg. waiting time = " << totalWT / n << "\n";
    cout << "Avg. turnaround time = " << totalTAT / n << "\n";
    return 0;
}
