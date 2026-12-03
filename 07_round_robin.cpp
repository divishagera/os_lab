#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
using namespace std;

int main() {
    int n;
    cout << "Enter Total Number of Processes: ";
    cin >> n;

    vector<int> at(n), bt(n), rem(n);
    for (int i = 0; i < n; i++) {
        cout << "Enter Details of Process " << i + 1 << "\n";
        cout << "Arrival Time: ";
        cin >> at[i];
        cout << "Burst Time: ";
        cin >> bt[i];
        rem[i] = bt[i];
    }

    int q;
    cout << "Enter Time Slot: ";
    cin >> q;

    int left = n, time = 0, i = 0;
    float totalWT = 0, totalTAT = 0;

    cout << "Process ID\tBurst Time\tTurnaround Time\tWaiting Time\n";
    while (left > 0) {
        if (rem[i] > 0) {
            int run = min(rem[i], q);   // run for one slot (or less if it finishes)
            rem[i] -= run;
            time += run;

            if (rem[i] == 0) {          // process finished
                left--;
                int tat = time - at[i];
                int wt = tat - bt[i];
                cout << "Process No " << i + 1 << "\t\t" << bt[i] << "\t\t" << tat << "\t\t" << wt << "\n";
                totalWT += wt;
                totalTAT += tat;
            }
        }

        // move to the next process that has arrived, else go back to the first
        if (i == n - 1 || at[i + 1] > time) i = 0;
        else i++;
    }

    cout << fixed << setprecision(2);
    cout << "\nAverage Waiting Time: " << totalWT / n << "\n";
    cout << "Average Turnaround Time: " << totalTAT / n << "\n";
    return 0;
}
