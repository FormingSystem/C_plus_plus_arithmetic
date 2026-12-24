#include <bit>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    constexpr int mod = 1000000007;
    std::vector<unsigned> outgoing(n, 0);
    std::vector<std::vector<int>> flights(n, std::vector<int>(n));
    while (m--) {
        int a, b;
        std::cin >> a >> b;
        --a;
        --b;
        outgoing[a] |= 1u << b;
        ++flights[a][b];
    }

    const unsigned full = (1u << n) - 1;
    const unsigned finish = 1u << (n - 1);
    std::vector<int> dp((full + 1) * n, 0);
    auto at = [&](unsigned mask, int u) -> int& {
        return dp[mask * n + u];
    };
    at(1, 0) = 1;
    // 起点必须出现，终点只在最后一步加入。
    for (unsigned mask = 1; mask < finish; mask += 2) {
        unsigned available = full ^ mask;
        if (available != finish) available ^= finish;
        for (int u = 0; u < n - 1; ++u) {
            int ways = at(mask, u);
            if (!ways) continue;
            unsigned unused = available & outgoing[u];
            while (unused != 0) {
                int v = std::countr_zero(unused);
                unused &= unused - 1;
                unsigned next = mask | (1u << v);
                int& target = at(next, v);
                target = static_cast<int>((target + 1LL * ways * flights[u][v]) % mod);
            }
        }
    }
    std::cout << at(full, n - 1) << '\n';
}
