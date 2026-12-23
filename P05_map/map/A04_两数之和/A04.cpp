#include <iostream>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    long long target;
    std::cin >> n >> target;
    std::map<long long, int> first;
    for (int j = 1; j <= n; ++j) {
        long long x;
        std::cin >> x;
        auto it = first.find(target - x);
        if (it != first.end()) {
            std::cout << it->second << ' ' << j << '\n';
            return 0;
        }
        first.try_emplace(x, j);  // 键已存在就保留最早位置
    }
    std::cout << -1 << '\n';
}
