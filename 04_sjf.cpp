#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

struct Process { int id, bt; };

int main() {
    int n;
    cout << "Enter number of processes: ";
    cin >> n;

    vector<Process> p(n);
    cout << "\nEnter Burst Time:\n";
    for (int i = 0; i < n; i++) {
        cout << "p" << i + 1 << ": ";
        cin >> p[i].bt;
        p[i].id = i + 1;
    }

    // Shortest job first: sort by burst time
    stable_sort(p.begin(), p.end(), [](Process a, Process b) { return a.bt < b.bt; });

    float totalWT = 0, totalTAT = 0;
    int wt = 0;

    cout << "\nProcess\tBurst Time\tWaiting Time\tTurnaround Time";
    for (int i = 0; i < n; i++) {
        int tat = wt + p[i].bt;
        cout << "\np" << p[i].id << "\t\t" << p[i].bt << "\t\t" << wt << "\t\t" << tat;
        totalWT += wt;
        totalTAT += tat;
        wt += p[i].bt;
    }

    cout << fixed << setprecision(2);
    cout << "\n\nAverage Waiting Time = " << totalWT / n;
    cout << "\nAverage Turnaround Time = " << totalTAT / n << "\n";
    return 0;
}
