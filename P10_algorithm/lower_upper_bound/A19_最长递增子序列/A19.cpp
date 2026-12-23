#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> tails;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        // tails[j] 表示长度 j + 1 的严格递增子序列的最小末值。
        auto it = std::lower_bound(tails.begin(), tails.end(), x);
        if (it == tails.end()) tails.push_back(x);
        else *it = x;
    }
    std::cout << tails.size() << '\n';
}
