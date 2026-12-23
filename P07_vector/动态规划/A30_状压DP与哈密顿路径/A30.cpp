#include <algorithm>
#include <bit>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> w(n, vector<int>(n));
    for (auto& row : w) {
        for (int& x : row) cin >> x;
    }

    const long long INF = 1LL << 60;
    const int full = (1 << n) - 1;
    // 每个集合占连续 n 个位置，每个位置对应一个终点。
    vector<long long> dp((full + 1) * n, INF);
    auto at = [&](int mask, int u) -> long long& {
        return dp[mask * n + u];
    };
    at(1, 0) = 0;
    for (int mask = 1; mask <= full; ++mask) {
        for (int u = 0; u < n; ++u) {
            long long cost = at(mask, u);
            if (cost == INF) continue;
            // full 只覆盖低 n 位。每轮取出一个还没去过的站点。
            unsigned unused = static_cast<unsigned>(full ^ mask);
            while (unused != 0) {
                int v = std::countr_zero(unused);
                unused &= unused - 1;
                if (w[u][v] < 0) continue;
                int next = mask | (1 << v);
                if (v == n - 1 && next != full) continue;
                at(next, v) = min(at(next, v), cost + w[u][v]);
            }
        }
    }
    long long answer = at(full, n - 1);
    cout << (answer == INF ? -1 : answer) << '\n';
}
