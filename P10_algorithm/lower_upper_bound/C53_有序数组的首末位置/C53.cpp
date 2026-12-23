#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, x;
    std::cin >> n >> x;
    std::vector<int> a(n);
    for (int& v : a) std::cin >> v;
    auto [lo, hi] = std::equal_range(a.begin(), a.end(), x);
    if (lo == hi) std::cout << "-1 -1\n";
    else std::cout << (lo - a.begin() + 1) << ' ' << (hi - a.begin()) << '\n';
}
