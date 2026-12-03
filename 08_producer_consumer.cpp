#include <iostream>
using std::cout;
using std::cin;

// Semaphores: buffer of size 3
int mtx = 1, full = 0, empty = 3, x = 0;

void semWait(int &s)   { s--; }
void semSignal(int &s) { s++; }

void producer() {
    semWait(mtx);
    semSignal(full);
    semWait(empty);
    x++;
    cout << "\nProducer produces the item " << x;
    semSignal(mtx);
}

void consumer() {
    semWait(mtx);
    semWait(full);
    semSignal(empty);
    cout << "\nConsumer consumes item " << x;
    x--;
    semSignal(mtx);
}

int main() {
    int choice;
    cout << "\n1.PRODUCER\n2.CONSUMER\n3.EXIT\n";

    while (true) {
        cout << "\nENTER YOUR CHOICE\n";
        cin >> choice;

        if (choice == 1) {
            if (mtx == 1 && empty != 0) producer();
            else cout << "BUFFER IS FULL\n";
        } else if (choice == 2) {
            if (mtx == 1 && full != 0) consumer();
            else cout << "BUFFER IS EMPTY\n";
        } else if (choice == 3) {
            break;
        }
    }
    return 0;
}
