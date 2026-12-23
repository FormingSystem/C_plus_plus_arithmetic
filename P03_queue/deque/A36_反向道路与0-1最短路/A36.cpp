#include <deque>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    using Edge = std::pair<int, int>;  // 路口、反转代价
    std::vector<std::vector<Edge>> graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].emplace_back(v, 0);
        graph[v].emplace_back(u, 1);
    }

    const int inf = n;  // 一条简单路径至多用 n - 1 条边。
    std::vector<int> dist(n + 1, inf);
    std::deque<std::pair<int, int>> q;  // 暂定代价、路口
    dist[1] = 0;
    q.emplace_back(0, 1);
    while (!q.empty()) {
        auto [cost, u] = q.front();
        q.pop_front();
        if (cost != dist[u]) continue;
        for (auto [v, w] : graph[u]) {
            int next = cost + w;
            if (next >= dist[v]) continue;
            dist[v] = next;
            if (w == 0) q.emplace_front(next, v);
            else q.emplace_back(next, v);
        }
    }
    std::cout << (dist[n] == inf ? -1 : dist[n]) << '\n';
}
