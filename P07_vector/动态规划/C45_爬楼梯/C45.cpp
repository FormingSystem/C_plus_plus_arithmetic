#include <iostream>
#include <vector>

int main() {
    int n;
    if (!(std::cin >> n)) return 0;
    constexpr int mod = 1000000007;
    std::vector<int> ways(n + 1, 0);
    ways[0] = 1;  // 空走法
    if (n >= 1) ways[1] = 1;
    for (int i = 2; i <= n; ++i) {
        ways[i] = (ways[i - 1] + ways[i - 2]) % mod;
    }
    std::cout << ways[n] << '\n';
}
