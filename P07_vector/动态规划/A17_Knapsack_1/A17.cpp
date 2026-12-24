#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, capacity;
    if (!(std::cin >> n >> capacity)) return 0;
    std::vector<long long> dp(capacity + 1, 0);
    for (int i = 0; i < n; ++i) {
        int w, v;
        std::cin >> w >> v;
        // 倒序确保 dp[c - w] 还没有使用当前装备。
        for (int c = capacity; c >= w; --c) {
            dp[c] = std::max(dp[c], dp[c - w] + v);
        }
    }
    std::cout << dp[capacity] << '\n';
}
