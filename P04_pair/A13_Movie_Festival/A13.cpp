#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    // 把结束时间放在 first，借用 pair 的字典序。
    std::vector<std::pair<int, int>> movies(n);
    for (auto& [finish, start] : movies) std::cin >> start >> finish;
    std::sort(movies.begin(), movies.end());

    int available = 0, count = 0;
    for (auto [finish, start] : movies) {
        if (start >= available) {
            ++count;
            available = finish;
        }
    }
    std::cout << count << '\n';
}
