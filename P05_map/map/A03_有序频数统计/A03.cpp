#include <iostream>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::map<int, int> count;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        ++count[x];  // 新条码对应的 int 从 0 开始
    }
    std::cout << count.size() << '\n';
    for (const auto& [key, times] : count) {
        std::cout << key << ' ' << times << '\n';
    }
}
