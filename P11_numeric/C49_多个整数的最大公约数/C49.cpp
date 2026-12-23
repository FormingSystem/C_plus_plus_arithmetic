#include <iostream>
#include <numeric>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    long long g = 0;
    for (int i = 0; i < n; ++i) {
        long long x;
        std::cin >> x;
        g = std::gcd(g, x);  // 两个操作数都能在共同类型中表示绝对值。
    }
    std::cout << g << '\n';
}
