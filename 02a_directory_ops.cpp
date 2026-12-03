#include <iostream>
#include <cstdio>
#include <dirent.h>
using namespace std;

int main() {
    string name;
    cout << "ENTER DIRECTORY NAME: ";
    cin >> name;

    DIR *dir = opendir(name.c_str());
    if (dir == NULL) {
        perror("Error opening directory");
        return 1;
    }

    dirent *entry;
    while ((entry = readdir(dir)) != NULL)
        cout << entry->d_name << "\n";

    closedir(dir);
    return 0;
}
