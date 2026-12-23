#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::ranges::sort(a);
    auto tail = std::ranges::unique(a);
    a.erase(tail.begin(), tail.end());
    for (int i = 0; i < static_cast<int>(a.size()); ++i)
        std::cout << (i ? " " : "") << a[i];
    std::cout << '\n';
}
