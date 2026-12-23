#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, days;
    std::cin >> n >> days;
    std::vector<int> weights(n);
    for (int& w : weights) std::cin >> w;

    // 搜索下界已经保证单个包裹能装下。
    auto feasible = [&](long long capacity) {
        int used = 1;
        long long load = 0;
        for (int w : weights) {
            if (load + w > capacity) {
                if (++used > days) return false;
                load = 0;
            }
            load += w;
        }
        return true;
    };

    long long lo = *std::max_element(weights.begin(), weights.end());
    long long hi = std::accumulate(weights.begin(), weights.end(), 0LL);
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;
        if (feasible(mid)) hi = mid;
        else lo = mid + 1;
    }
    std::cout << lo << '\n';
}
