#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/types.h>

#define SEGSIZE 100

int main(int argc, char *argv[]) {
    int shmid;
    key_t key;
    char *segptr;
    char buff[] = "poooda";

    // Generate a unique key for shared memory segment
    key = ftok(".", 's');

    // Create shared memory segment if it does not already exist
    if ((shmid = shmget(key, SEGSIZE, IPC_CREAT | IPC_EXCL | 0666)) == -1) {
        if ((shmid = shmget(key, SEGSIZE, 0)) == -1) {
            perror("shmget");
            exit(1);
        }
    }

    printf("Creating a new shared memory segment\n");
    printf("SHMID: %d\n", shmid);

    // Display shared memory segments
    system("ipcs -m");

    // Attach shared memory segment to process address space
    if ((segptr = (char *)shmat(shmid, 0, 0)) == (char *)-1) {
        perror("shmat");
        exit(1);
    }

    // Write data to shared memory
    printf("Writing data to shared memory...\n");
    strcpy(segptr, buff);
    printf("DONE\n");

    // Read data from shared memory
    printf("Reading data from shared memory...\n");
    printf("DATA: %s\n", segptr);
    printf("DONE\n");

    // Remove shared memory segment
    printf("Removing shared memory segment...\n");
    if (shmctl(shmid, IPC_RMID, 0) == -1) {
        printf("Can't remove shared memory segment...\n");
    } else {
        printf("Removed successfully\n");
    }

    return 0;
}
