#include <bitset>
#include <iostream>
#include <numeric>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    int sum = std::accumulate(a.begin(), a.end(), 0);
    if (sum % 2 != 0) {
        std::cout << "NO\n";
        return 0;
    }

    std::bitset<10001> can;  // 总和至多 20000，目标最远在第 10000 位。
    can.set(0);
    for (int x : a) {
        can |= can << x;  // 用旧状态生成选 x 的结果，同时保留不选的结果。
    }
    std::cout << (can.test(sum / 2) ? "YES" : "NO") << '\n';
}
