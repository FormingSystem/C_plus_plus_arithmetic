#include <functional>
#include <iostream>
#include <limits>
#include <queue>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, s;
    if (!(std::cin >> n >> m >> s)) return 0;
    using Edge = std::pair<int, int>;  // 终点、耗时
    std::vector<std::vector<Edge>> graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        std::cin >> u >> v >> w;
        graph[u].emplace_back(v, w);
    }

    using State = std::pair<long long, int>;  // 总耗时、站点
    std::priority_queue<State, std::vector<State>, std::greater<State>> heap;
    constexpr long long inf = std::numeric_limits<long long>::max() / 4;
    std::vector<long long> dist(n + 1, inf);
    dist[s] = 0;
    heap.emplace(0, s);
    while (!heap.empty()) {
        auto [d, u] = heap.top();
        heap.pop();
        if (d != dist[u]) continue;  // 这张旧记录入堆后，已出现更短的路。
        for (auto [v, w] : graph[u]) {
            if (d + w < dist[v]) {
                dist[v] = d + w;
                heap.emplace(dist[v], v);
            }
        }
    }

    for (int v = 1; v <= n; ++v) {
        if (v > 1) std::cout << ' ';
        std::cout << (dist[v] == inf ? -1 : dist[v]);
    }
    std::cout << '\n';
}
