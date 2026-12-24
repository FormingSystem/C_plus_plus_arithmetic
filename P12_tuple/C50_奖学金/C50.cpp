#include <algorithm>
#include <iostream>
#include <tuple>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::tuple<long long, int, int>> rank;
    rank.reserve(n);
    for (int i = 0; i < n; ++i) {
        int id = i + 1, a, b, c;
        std::cin >> a >> b >> c;
        long long total = 0LL + a + b + c;
        rank.emplace_back(-total, -a, id);
    }
    std::sort(rank.begin(), rank.end());
    for (int i = 0; i < 5; ++i) {
        const auto& entry = rank[i];
        std::cout << std::get<2>(entry) << ' ' << -std::get<0>(entry) << '\n';
    }
}
