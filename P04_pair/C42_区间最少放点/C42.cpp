#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::pair<int, int>> segments;
    segments.reserve(n);
    for (int i = 0; i < n; ++i) {
        int l, r;
        std::cin >> l >> r;
        segments.emplace_back(r, l);
    }
    std::sort(segments.begin(), segments.end());

    int count = 0, last = 0;
    for (auto [r, l] : segments) {
        // 还没放过点时 last 不参与判断，负坐标同样适用。
        if (count == 0 || l > last) {
            last = r;
            ++count;
        }
    }
    std::cout << count << '\n';
}
