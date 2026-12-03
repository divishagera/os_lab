#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

struct Process { int id, bt, pri; };

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    cout << "\nEnter Burst Time and Priority:\n";
    for (int i = 0; i < n; i++) {
        cout << "Enter Burst time p" << i + 1 << ": ";
        cin >> p[i].bt;
        cout << "Enter Priority p" << i + 1 << ": ";
        cin >> p[i].pri;
        p[i].id = i + 1;
    }

    // Lower number = higher priority
    stable_sort(p.begin(), p.end(), [](Process a, Process b) { return a.pri < b.pri; });

    float totalWT = 0, totalTAT = 0;
    int wt = 0;

    cout << "\nProcess\tBurst Time\tPriority\tWaiting Time\tTurnaround Time\n";
    for (int i = 0; i < n; i++) {
        int tat = wt + p[i].bt;
        cout << "p" << p[i].id << "\t\t" << p[i].bt << "\t\t" << p[i].pri << "\t\t"
             << wt << "\t\t" << tat << "\n";
        totalWT += wt;
        totalTAT += tat;
        wt += p[i].bt;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time = " << totalWT / n << "\n";
    cout << "Average Turnaround Time = " << totalTAT / n << "\n";
    return 0;
}
