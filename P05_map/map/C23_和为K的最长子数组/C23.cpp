#include <algorithm>
#include <iostream>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long long k;
    std::cin >> n >> k;
    std::map<long long, int> first;
    first.emplace(0, 0);
    long long sum = 0;
    int best = 0;
    for (int i = 1; i <= n; ++i) {
        long long x;
        std::cin >> x;
        sum += x;
        auto it = first.find(sum - k);
        if (it != first.end()) best = std::max(best, i - it->second);
        first.emplace(sum, i);
    }
    std::cout << best << '\n';
}
