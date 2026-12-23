#include <algorithm>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<std::vector<int>> cost(n, std::vector<int>(n));
    for (auto& row : cost)
        for (int& x : row) std::cin >> x;
    std::vector<int> order(n - 1);
    std::iota(order.begin(), order.end(), 1);
    long long best = std::numeric_limits<long long>::max();
    do {
        long long sum = 0;
        int last = 0;
        for (int city : order) {
            sum += cost[last][city];
            last = city;
        }
        best = std::min(best, sum + cost[last][0]);
    } while (std::next_permutation(order.begin(), order.end()));
    std::cout << best << '\n';
}
