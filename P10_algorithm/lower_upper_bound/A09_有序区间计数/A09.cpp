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
    while (q--) {
        int low, high;
        std::cin >> low >> high;
        auto begin = std::lower_bound(a.begin(), a.end(), low);
        auto end = std::upper_bound(a.begin(), a.end(), high);
        std::cout << end - begin << '\n';
    }
}
