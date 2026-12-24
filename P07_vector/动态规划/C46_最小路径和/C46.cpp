#include <algorithm>
#include <iostream>
#include <vector>

class Solution {
public:
    int minPathSum(std::vector<std::vector<int>>& grid) {
        int n = static_cast<int>(grid.size());
        int m = static_cast<int>(grid[0].size());
        std::vector<int> dp(m);
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                int x = grid[i][j];
                if (i == 0 && j == 0) dp[j] = x;
                else if (i == 0) dp[j] = dp[j - 1] + x;
                else if (j == 0) dp[j] += x;
                else dp[j] = std::min(dp[j], dp[j - 1]) + x;
            }
        }
        return dp.back();
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<std::vector<int>> grid(n, std::vector<int>(m));
    for (auto& row : grid) for (int& x : row) std::cin >> x;
    std::cout << Solution{}.minPathSum(grid) << '\n';
}
