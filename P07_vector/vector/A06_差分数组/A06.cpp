#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    std::cin >> n >> m;
    std::vector<long long> price(n + 1), delta(n + 2);
    for (int i = 1; i <= n; ++i) std::cin >> price[i];
    while (m--) {
        int l, r;
        long long d;
        std::cin >> l >> r >> d;
        delta[l] += d;
        delta[r + 1] -= d;  // r == n 时落到预留的 n + 1
    }
    long long change = 0;
    for (int i = 1; i <= n; ++i) {
        change += delta[i];
        if (i > 1) std::cout << ' ';
        std::cout << price[i] + change;
    }
    std::cout << '\n';
}
