#include <algorithm>
#include <iostream>
#include <stack>
#include <utility>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::stack<std::pair<int, int>> pending;  // 最早左端、高度
    long long best = 0;
    for (int i = 0; i <= n; ++i) {
        int h = 0;
        if (i < n) std::cin >> h;  // 最后一轮用 0 结算剩余矩形。
        int start = i;
        while (!pending.empty() && pending.top().second >= h) {
            auto [left, height] = pending.top();
            pending.pop();
            best = std::max(best, 1LL * height * (i - left));
            start = left;
        }
        if (h > 0) pending.emplace(start, h);
    }
    std::cout << best << '\n';
}
