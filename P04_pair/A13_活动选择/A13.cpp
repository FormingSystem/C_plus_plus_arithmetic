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
    std::vector<std::pair<int, int>> meetings(n);
    for (auto& [finish, start] : meetings) std::cin >> start >> finish;
    std::sort(meetings.begin(), meetings.end());

    int available = 0, count = 0;
    for (auto [finish, start] : meetings) {
        if (start >= available) {
            ++count;
            available = finish;
        }
    }
    std::cout << count << '\n';
}
