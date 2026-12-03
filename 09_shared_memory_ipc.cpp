#include <iostream>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sys/ipc.h>
#include <sys/shm.h>
using namespace std;

#define SEGSIZE 100

int main() {
    key_t key = ftok(".", 's');   // unique key for the segment

    // Create the segment, or use it if it already exists
    int shmid = shmget(key, SEGSIZE, IPC_CREAT | 0666);
    if (shmid == -1) {
        perror("shmget");
        exit(1);
    }

    cout << "Creating a new shared memory segment\n";
    cout << "SHMID: " << shmid << "\n";
    cout.flush();
    system("ipcs -m");   // list shared memory segments

    // Attach the segment to this process
    char *seg = (char *)shmat(shmid, NULL, 0);
    if (seg == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    cout << "Writing data to shared memory...\n";
    strcpy(seg, "poooda");
    cout << "DONE\n";

    cout << "Reading data from shared memory...\n";
    cout << "DATA: " << seg << "\n";
    cout << "DONE\n";

    cout << "Removing shared memory segment...\n";
    if (shmctl(shmid, IPC_RMID, NULL) == -1)
        cout << "Can't remove shared memory segment...\n";
    else
        cout << "Removed successfully\n";

    return 0;
}
