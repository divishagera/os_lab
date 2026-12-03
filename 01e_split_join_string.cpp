#include <iostream>
#include <sstream>
using namespace std;

int main() {
    string input, word, result;

    cout << "Enter a string: ";
    getline(cin, input);

    stringstream ss(input);
    cout << "Split words:\n";
    while (ss >> word) {
        cout << word << "\n";
        if (!result.empty()) result += "-";   // separator
        result += word;
    }

    cout << "Joined string: " << result << "\n";
    return 0;
}
