#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int k;
    if (!(std::cin >> k)) return 0;
    std::vector<std::vector<int>> rows(k);
    using Item = std::tuple<int, int, int>;  // 数值、表号、表内下标
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> heap;
    for (int i = 0; i < k; ++i) {
        int len;
        std::cin >> len;
        rows[i].resize(len);
        for (int& x : rows[i]) std::cin >> x;
        if (len > 0) heap.emplace(rows[i][0], i, 0);
    }

    bool first = true;
    while (!heap.empty()) {
        auto [value, row, col] = heap.top();
        heap.pop();
        if (!first) std::cout << ' ';
        first = false;
        std::cout << value;
        ++col;
        if (col < static_cast<int>(rows[row].size())) {
            heap.emplace(rows[row][col], row, col);
        }
    }
    std::cout << '\n';
}
