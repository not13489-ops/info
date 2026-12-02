#include <iostream>
using namespace std;

void process(int a[]) {
    int minimum = a[0];
    for (int i = 1; i < 5; i++) {
        if (a[i] < minimum) {
            minimum = a[i];
        }
    }

    cout << "Before: ";
    for (int i = 0; i < 5; i++) {
        cout << a[i] << ' ';
    }
    cout << '\n';

    for (int i = 0; i < 5; i++) {
        a[i] *= minimum;
    }

    cout << "After: ";
    for (int i = 0; i < 5; i++) {
        cout << a[i] << ' ';
    }
    cout << '\n';
}

int main() {
    int a[5], b[5];

    for (int i = 0; i < 5; i++) {
        cin >> a[i];
    }
    for (int i = 0; i < 5; i++) {
        cin >> b[i];
    }

    cout << "\nArray A\n";
    process(a);
    cout << "\nArray B\n";
    process(b);

    return 0;
}