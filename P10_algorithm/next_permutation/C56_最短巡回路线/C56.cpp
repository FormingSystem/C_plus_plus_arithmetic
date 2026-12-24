#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, target;
    std::cin >> n >> target;
    std::vector<std::vector<int>> cost(n, std::vector<int>(n));
    for (auto& row : cost)
        for (int& x : row) std::cin >> x;
    std::vector<int> order(n - 1);
    std::iota(order.begin(), order.end(), 1);
    int count = 0;
    do {
        long long sum = 0;
        int last = 0;
        for (int city : order) {
            sum += cost[last][city];
            last = city;
        }
        if (sum + cost[last][0] == target) ++count;
    } while (std::next_permutation(order.begin(), order.end()));
    std::cout << count << '\n';
}
