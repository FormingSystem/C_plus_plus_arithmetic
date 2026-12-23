#include <bitset>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::bitset<501>> reach(n + 1);
    for (int i = 1; i <= n; ++i) reach[i].set(i);
    while (m--) {
        int u, v;
        std::cin >> u >> v;
        reach[u].set(v);
    }
    for (int k = 1; k <= n; ++k)
        for (int i = 1; i <= n; ++i)
            if (reach[i].test(k)) reach[i] |= reach[k];
    while (q--) {
        int u, v;
        std::cin >> u >> v;
        std::cout << (reach[u].test(v) ? "YES\n" : "NO\n");
    }
}
