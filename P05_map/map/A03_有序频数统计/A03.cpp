#include <iostream>
#include <map>

int main() {
    int n;
    std::cin >> n;
    std::map<int, long long> total;
    for (int i = 0; i < n; ++i) {
        int x, y;
        std::cin >> x >> y;
        total[x] += y;
    }
    for (auto [x, value] : total) std::cout << x << ' ' << value << '\n';
}
