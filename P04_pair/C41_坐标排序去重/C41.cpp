#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<std::pair<int, int>> points(n);
    for (auto& [x, y] : points) std::cin >> x >> y;

    // pair 默认先比较横坐标，再比较纵坐标。
    std::sort(points.begin(), points.end());
    auto stop = std::unique(points.begin(), points.end());
    points.erase(stop, points.end());

    std::cout << points.size() << '\n';
    for (auto [x, y] : points) std::cout << x << ' ' << y << '\n';
}
