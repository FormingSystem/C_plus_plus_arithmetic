#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<long long> take(n + 1), skip(n + 1, 0);
    for (int u = 1; u <= n; ++u) std::cin >> take[u];
    std::vector<std::vector<int>> graph(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    // 任取 1 为根，建立父亲先于孩子的顺序。
    std::vector<int> parent(n + 1, 0), order{1};
    for (std::size_t i = 0; i < order.size(); ++i) {
        int u = order[i];
        for (int v : graph[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }

    // 反向遍历时，孩子的两个状态已结算，直接累加到父亲。
    for (auto it = order.rbegin(); it != order.rend(); ++it) {
        int u = *it;
        if (u == 1) continue;
        int p = parent[u];
        take[p] += skip[u];
        skip[p] += std::max(take[u], skip[u]);
    }
    std::cout << std::max(take[1], skip[1]) << '\n';
}
