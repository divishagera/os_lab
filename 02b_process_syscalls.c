#include <stdio.h>
#include <unistd.h>
#include <stdlib.h> // Required for exit()

int main() {
    int pid, pid1, pid2;

    pid = fork(); // Create a new process
    if (pid == -1) {
        printf("ERROR IN PROCESS CREATION\n");
        exit(1); // Exit if process creation fails
    }

    if (pid != 0) {
        // Parent process
        pid1 = getpid();
        printf("\nThe parent process ID is %d\n", pid1);
    } else {
        // Child process
        pid2 = getpid();
        printf("\nThe child process ID is %d\n", pid2);
    }

    return 0;
}
