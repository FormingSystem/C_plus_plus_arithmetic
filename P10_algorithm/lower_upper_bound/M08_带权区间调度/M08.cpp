#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

struct Booking {
    int start, finish, rent;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Booking> a(n);
    for (Booking& b : a) cin >> b.start >> b.finish >> b.rent;
    sort(a.begin(), a.end(), [](const Booking& x, const Booking& y) {
        if (x.finish != y.finish) return x.finish < y.finish;
        return x.start < y.start;
    });

    vector<int> ends(n);
    vector<long long> dp(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        // 已处理的前 i 份中，恰好有 p 份在本次开始前或开始时结束。
        auto it = upper_bound(ends.begin(), ends.begin() + i, a[i].start);
        int p = static_cast<int>(it - ends.begin());
        dp[i + 1] = max(dp[i], dp[p] + a[i].rent);
        ends[i] = a[i].finish;
    }
    cout << dp[n] << '\n';
}
