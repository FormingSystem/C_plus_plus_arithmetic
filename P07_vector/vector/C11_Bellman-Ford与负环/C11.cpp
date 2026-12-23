#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

struct Edge {
    int from, to;
    long long cost;
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;
    std::vector<Edge> edges(m);
    std::vector<std::vector<int>> graph(n + 1);
    for (auto& e : edges) {
        std::cin >> e.from >> e.to >> e.cost;
        graph[e.from].push_back(e.to);
    }

    constexpr long long inf = 1LL << 60;
    std::vector<long long> dist(n + 1, inf), next(n + 1);
    dist[s] = 0;
    for (int step = 1; step < n; ++step) {
        // 起点读上轮 dist，终点在 next 中保留所有候选的最小值。
        next = dist;
        for (auto [u, v, w] : edges) {
            if (dist[u] == inf) continue;
            next[v] = std::min(next[v], dist[u] + w);
        }
        dist.swap(next);
    }

    // 第 n 轮仍能变小的终点，以及从这些终点能走到的点，均无下界。
    std::vector<char> unbounded(n + 1, 0);
    std::queue<int> q;
    for (auto [u, v, w] : edges) {
        if (dist[u] == inf || dist[u] + w >= dist[v] || unbounded[v]) continue;
        unbounded[v] = 1;
        q.push(v);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : graph[u]) {
            if (unbounded[v]) continue;
            unbounded[v] = 1;
            q.push(v);
        }
    }
    for (int v = 1; v <= n; ++v) {
        if (v > 1) std::cout << ' ';
        if (unbounded[v]) std::cout << "-INF";
        else if (dist[v] == inf) std::cout << "INF";
        else std::cout << dist[v];
    }
    std::cout << '\n';
}
