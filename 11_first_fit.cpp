#include <iostream>
#include <vector>
using namespace std;

int main() {
    int nb, np;
    cout << "Enter number of blocks: ";
    cin >> nb;
    vector<int> block(nb);
    cout << "\nEnter size of each block: ";
    for (int i = 0; i < nb; i++) cin >> block[i];

    cout << "\nEnter number of processes: ";
    cin >> np;
    vector<int> proc(np);
    cout << "\nEnter size of each process: ";
    for (int i = 0; i < np; i++) cin >> proc[i];

    vector<int> owner(nb, -1);   // which process each block holds (-1 = free)

    // First fit: give each process the first free block big enough
    for (int i = 0; i < np; i++) {
        for (int j = 0; j < nb; j++) {
            if (owner[j] == -1 && block[j] >= proc[i]) {
                owner[j] = i;
                break;
            }
        }
    }

    cout << "\nBlock no.\tsize\t\tprocess no.\t\tsize";
    for (int j = 0; j < nb; j++) {
        cout << "\n" << j + 1 << "\t\t" << block[j] << "\t\t";
        if (owner[j] != -1)
            cout << owner[j] + 1 << "\t\t\t" << proc[owner[j]];
        else
            cout << "Not allocated";
    }
    cout << "\n";
    return 0;
}
