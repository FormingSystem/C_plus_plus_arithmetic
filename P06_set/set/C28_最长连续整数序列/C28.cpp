#include <algorithm>
#include <iostream>
#include <set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::set<int> values;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        values.insert(x);
    }

    auto it = values.begin();
    int prev = *it;
    int run = 1, best = 1;
    for (++it; it != values.end(); ++it) {
        int x = *it;
        run = (x == prev + 1) ? run + 1 : 1;
        best = std::max(best, run);
        prev = x;
    }
    std::cout << best << '\n';
}
