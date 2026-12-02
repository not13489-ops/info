#include <iostream>
#include <set>
using namespace std;

set<int> readset() {
	set<int> s;
	int n, x;

	cin >> n;

	for (int i = 0; i < n; i++) {
		cin >> x;
		s.insert(x);
	}

	return s;
}

int main() {
	set<int> a = readset();
	set<int> b = readset();

	for (int x : a) {
		if (b.count(x) > 0 && x % 2 == 0) {
			cout << x << " ";
		}
	}

	cout << "\n";

	return 0;
}