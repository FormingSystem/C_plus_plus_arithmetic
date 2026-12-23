#include <algorithm>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, low;
    std::cin >> n >> low;
    int best = 0;
    for (int i = 1; i < n; ++i) {
        int price;
        std::cin >> price;
        best = std::max(best, price - low);
        low = std::min(low, price);
    }
    std::cout << best << '\n';
}
