#include <algorithm>
#include <iostream>
#include <vector>

class Solution {
public:
    int coinChange(std::vector<int>& coins, int x) {
        const int inf = x + 1;
        std::vector<int> dp(x + 1, inf);
        dp[0] = 0;
        for (int coin : coins) {
            // 正序允许 dp[amount - coin] 已经用过当前面额。
            for (int amount = coin; amount <= x; ++amount) {
                dp[amount] = std::min(dp[amount], dp[amount - coin] + 1);
            }
        }
        return dp[x] == inf ? -1 : dp[x];
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, x;
    std::cin >> n >> x;
    std::vector<int> coins(n);
    for (int& coin : coins) std::cin >> coin;
    std::cout << Solution{}.coinChange(coins, x) << '\n';
}
