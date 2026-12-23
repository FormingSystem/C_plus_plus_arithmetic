#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<long long> dp(m, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            long long x;
            std::cin >> x;
            if (i == 0 && j == 0) dp[j] = x;
            else if (i == 0) dp[j] = dp[j - 1] + x;
            else if (j == 0) dp[j] += x;
            // dp[j] 尚是上方的值，左边已更新为本行的值。
            else dp[j] = std::min(dp[j], dp[j - 1]) + x;
        }
    }
    std::cout << dp.back() << '\n';
}
