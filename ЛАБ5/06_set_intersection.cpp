#include <iostream>
#include <set>
using namespace std;

int main() {
	int n, m, x;

	set<int>a, b;

	cin >> n;

	for (int i = 0; i < n; i++) {
		cin >> x;
		a.insert(x);
	}

	cin >> m;
	for (int i = 0; i < m; i++) {
		cin >> x;
		b.insert(x);
	}

	for (int x : a) {
		if (b.count(x) > 0 && x % 2 == 0) {
			cout << x << " ";
		}
	}

	return 0;
}
