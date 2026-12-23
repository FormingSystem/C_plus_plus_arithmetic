#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, limit;
    std::cin >> n >> limit;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::sort(a.begin(), a.end());
    int l = 0, r = n - 1, boats = 0;
    while (l <= r) {
        if (l < r && a[l] + a[r] <= limit) ++l;
        --r;
        ++boats;
    }
    std::cout << boats << '\n';
}
