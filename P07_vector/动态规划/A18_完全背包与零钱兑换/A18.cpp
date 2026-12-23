#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, x;
    if (!(std::cin >> n >> x)) return 0;
    const int inf = x + 1;
    std::vector<int> dp(x + 1, inf);
    dp[0] = 0;
    for (int i = 0; i < n; ++i) {
        int coin;
        std::cin >> coin;
        // 正序允许 dp[amount - coin] 已经用过当前面额。
        for (int amount = coin; amount <= x; ++amount) {
            dp[amount] = std::min(dp[amount], dp[amount - coin] + 1);
        }
    }
    std::cout << (dp[x] == inf ? -1 : dp[x]) << '\n';
}
