#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    long long total = std::accumulate(a.begin(), a.end(), 0LL);
    long long left = 0;
    for (int i = 0; i < n; ++i) {
        // 当前项尚未进入左侧，也必须从总和中扣除。
        long long right = total - left - a[i];
        if (left == right) {
            std::cout << i + 1 << '\n';
            return 0;
        }
        left += a[i];
    }
    std::cout << -1 << '\n';
}
