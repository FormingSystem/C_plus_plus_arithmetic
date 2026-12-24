#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::ranges::sort(a);
    while (q--) {
        int low, high;
        std::cin >> low >> high;
        if (low > high) {
            std::cout << 0 << '\n';
            continue;
        }
        auto begin = std::ranges::lower_bound(a, low);
        auto end = std::ranges::upper_bound(a, high);
        std::cout << end - begin << '\n';
    }
}
