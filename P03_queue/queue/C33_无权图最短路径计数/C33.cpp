#include <iostream>
#include <queue>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;
    std::vector<std::vector<int>> graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    constexpr int mod = 1000000007;
    std::vector<int> dist(n + 1, -1), ways(n + 1, 0);
    std::queue<int> q;
    dist[s] = 0;
    ways[s] = 1;
    q.push(s);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : graph[u]) {
            if (dist[v] == -1) {
                dist[v] = dist[u] + 1;
                q.push(v);
            }
            // 第一次发现与后来同层前驱的贡献都要计入。
            if (dist[v] == dist[u] + 1) {
                ways[v] += ways[u];
                if (ways[v] >= mod) ways[v] -= mod;
            }
        }
    }
    for (int v = 1; v <= n; ++v) {
        if (v > 1) std::cout << ' ';
        std::cout << ways[v];
    }
    std::cout << '\n';
}
