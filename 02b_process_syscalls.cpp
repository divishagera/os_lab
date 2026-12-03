#include <iostream>
#include <cstdlib>
#include <unistd.h>
using namespace std;

int main() {
    pid_t pid = fork();   // create a new process

    if (pid == -1) {
        cout << "ERROR IN PROCESS CREATION\n";
        exit(1);
    }

    if (pid != 0)
        cout << "\nThe parent process ID is " << getpid() << "\n";
    else
        cout << "\nThe child process ID is " << getpid() << "\n";

    return 0;
}
