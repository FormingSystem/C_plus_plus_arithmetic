#include <algorithm>
#include <iostream>
#include <iterator>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    std::cin >> n >> q;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    while (q--) {
        long long x;
        std::cin >> x;
        auto it = std::lower_bound(a.begin(), a.end(), x);
        if (it == a.begin()) std::cout << a.front();
        else if (it == a.end()) std::cout << a.back();
        else {
            long long left = *std::prev(it);
            std::cout << (x - left <= *it - x ? left : *it);
        }
        std::cout << '\n';
    }
}
