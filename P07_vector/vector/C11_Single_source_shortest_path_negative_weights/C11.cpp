#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

struct Edge {
    int from, to;
    long long cost;
};

void solve(int n, int m, int queries, int s) {
    std::vector<Edge> edges(m);
    std::vector<std::vector<int>> graph(n);
    for (auto& e : edges) {
        std::cin >> e.from >> e.to >> e.cost;
        graph[e.from].push_back(e.to);
    }

    constexpr long long inf = 1LL << 60;
    std::vector<long long> dist(n, inf), next(n);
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
    std::vector<char> unbounded(n, 0);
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
    while (queries--) {
        int v;
        std::cin >> v;
        if (unbounded[v]) std::cout << "-Infinity";
        else if (dist[v] == inf) std::cout << "Impossible";
        else std::cout << dist[v];
        std::cout << '\n';
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, queries, s;
    bool first = true;
    while (std::cin >> n >> m >> queries >> s && n != 0) {
        if (!first) std::cout << '\n';
        first = false;
        solve(n, m, queries, s);
    }
}
