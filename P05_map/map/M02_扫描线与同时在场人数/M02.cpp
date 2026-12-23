#include <iostream>
#include <map>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    map<int, int> delta;
    for (int i = 0; i < n; ++i) {
        int s, e;
        cin >> s >> e;
        ++delta[s];
        --delta[e];
    }

    int active = 0, peak = 0, first = 0;
    for (auto [t, change] : delta) {
        // 同一时刻的进出一起结算，再看峰值。
        active += change;
        if (active > peak) {
            peak = active;
            first = t;
        }
    }
    cout << peak << ' ' << first << '\n';
}
