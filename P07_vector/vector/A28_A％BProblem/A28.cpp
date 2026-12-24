#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<char> prime(m + 1, 1);
    prime[0] = prime[1] = 0;
    for (int p = 2; 1LL * p * p <= m; ++p) {
        if (!prime[p]) continue;
        for (int x = p * p; x <= m; x += p) prime[x] = 0;
    }

    // prefix[t] 统计 [0,t) 中的素数个数。
    vector<int> prefix(m + 2, 0);
    for (int i = 0; i <= m; ++i) {
        prefix[i + 1] = prefix[i] + prime[i];
    }
    while (n--) {
        int l, r;
        cin >> l >> r;
        if (l < 1 || r > m) {
            cout << "Crossing the line\n";
            continue;
        }
        cout << prefix[r + 1] - prefix[l] << '\n';
    }
}
