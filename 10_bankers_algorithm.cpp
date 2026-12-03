#include <iostream>
#include <vector>
using namespace std;

int main() {
    int p, r;
    cout << "Enter the number of processes and resources: ";
    cin >> p >> r;

    vector<vector<int>> alloc(p, vector<int>(r)), maxm(p, vector<int>(r)), need(p, vector<int>(r));
    vector<int> avail(r);

    cout << "Enter the allocation matrix for resources of all processes (" << p << "x" << r << " matrix):\n";
    for (int i = 0; i < p; i++)
        for (int j = 0; j < r; j++) cin >> alloc[i][j];

    cout << "Enter the max resource requirements for each process (" << p << "x" << r << " matrix):\n";
    for (int i = 0; i < p; i++)
        for (int j = 0; j < r; j++) cin >> maxm[i][j];

    cout << "Enter the available resources: ";
    for (int j = 0; j < r; j++) cin >> avail[j];

    // Need = Max - Allocation
    cout << "\nNeed resources matrix is:\n";
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            need[i][j] = maxm[i][j] - alloc[i][j];
            cout << need[i][j] << "\t";
        }
        cout << "\n";
    }

    // Safety algorithm
    vector<bool> done(p, false);
    vector<int> safe;
    bool progress = true;

    while ((int)safe.size() < p && progress) {
        progress = false;
        for (int i = 0; i < p; i++) {
            if (done[i]) continue;

            bool canRun = true;
            for (int j = 0; j < r; j++)
                if (need[i][j] > avail[j]) canRun = false;

            if (canRun) {   // process finishes and releases its resources
                for (int j = 0; j < r; j++) avail[j] += alloc[i][j];
                done[i] = true;
                safe.push_back(i);
                progress = true;
            }
        }
    }

    if ((int)safe.size() < p) {
        cout << "Safe sequence does not exist\n";
        return 0;
    }

    cout << "\nAvailable resources after completion:\n";
    for (int j = 0; j < r; j++) cout << avail[j] << "\t";
    cout << "\nSafe sequence is:\n";
    for (int i : safe) cout << "p" << i << "\t";
    cout << "\n";
    return 0;
}
