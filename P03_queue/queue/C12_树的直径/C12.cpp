#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using Graph = std::vector<std::vector<int>>;

// 返回距 start 最远的一个点及其距离。
std::pair<int, int> farthest(const Graph& graph, int start) {
    std::vector<int> dist(graph.size(), -1);
    std::queue<int> q;
    dist[start] = 0;
    q.push(start);
    int best = start;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (dist[u] > dist[best]) best = u;
        for (int v : graph[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
    return {best, dist[best]};
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    Graph graph(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    int endpoint = farthest(graph, 1).first;
    std::cout << farthest(graph, endpoint).second << '\n';
}
