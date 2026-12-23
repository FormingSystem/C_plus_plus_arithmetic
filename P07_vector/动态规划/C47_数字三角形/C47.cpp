#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::vector<long long>> triangle(n);
    for (int i = 0; i < n; ++i) {
        triangle[i].resize(i + 1);
        for (auto& x : triangle[i]) std::cin >> x;
    }

    auto dp = triangle.back();  // 复制底行，强制路径走到最后一行。
    for (int i = n - 2; i >= 0; --i) {
        for (int j = 0; j <= i; ++j) {
            dp[j] = triangle[i][j] + std::max(dp[j], dp[j + 1]);
        }
    }
    std::cout << dp[0] << '\n';
}
