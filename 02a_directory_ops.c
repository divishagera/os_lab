#include <stdio.h>
#include <stdlib.h>
#include <dirent.h> // For directory operations

int main() {
    char dirname[256];
    struct dirent *dptr; // Struct to hold directory entry information
    DIR *dir;            // Pointer to directory

    printf("ENTER DIRECTORY NAME: ");
    scanf("%s", dirname);

    dir = opendir(dirname);
    if (dir == NULL) {
        perror("Error opening directory");
        return 1; // Exit with error
    }

    while ((dptr = readdir(dir)) != NULL) {
        printf("%s\n", dptr->d_name); // Print name of each entry
    }

    closedir(dir);
    return 0;
}
