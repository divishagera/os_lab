#include <iostream>
#include <vector>
using namespace std;

int main() {
    int nb, np;
    cout << "\n\t\t\tMemory Management Scheme - Best Fit";
    cout << "\nEnter the number of blocks: ";
    cin >> nb;
    cout << "Enter the number of processes: ";
    cin >> np;

    vector<int> block(nb + 1), proc(np + 1);   // 1-indexed
    cout << "\nEnter the size of the blocks:\n";
    for (int i = 1; i <= nb; i++) {
        cout << "Block no." << i << ": ";
        cin >> block[i];
    }
    cout << "\nEnter the size of the processes:\n";
    for (int i = 1; i <= np; i++) {
        cout << "Process no." << i << ": ";
        cin >> proc[i];
    }

    vector<bool> used(nb + 1, false);
    vector<int> chosen(np + 1, 0), frag(np + 1, 0);

    // Best fit: pick the free block that leaves the smallest leftover
    for (int i = 1; i <= np; i++) {
        for (int j = 1; j <= nb; j++) {
            int left = block[j] - proc[i];
            if (!used[j] && left >= 0 && (chosen[i] == 0 || left < frag[i])) {
                chosen[i] = j;
                frag[i] = left;
            }
        }
        if (chosen[i] != 0) used[chosen[i]] = true;
    }

    cout << "\nProcess_no\tProcess_size\tBlock_no\tBlock_size\tFragment";
    for (int i = 1; i <= np; i++) {
        if (chosen[i] == 0) continue;   // not allocated
        cout << "\n" << i << "\t\t" << proc[i] << "\t\t" << chosen[i] << "\t\t"
             << block[chosen[i]] << "\t\t" << frag[i];
    }
    cout << "\n";
    return 0;
}
