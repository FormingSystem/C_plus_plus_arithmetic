#include <iostream>
#include <queue>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q, root;
    if (!(std::cin >> n >> q >> root)) return 0;
    std::vector<std::vector<int>> graph(n + 1);
    for (int i = 1; i < n; ++i) {
        int u, v;
        std::cin >> u >> v;
        graph[u].push_back(v);
        graph[v].push_back(u);
    }

    int levels = 1;
    while ((1 << levels) <= n) ++levels;
    std::vector<std::vector<int>> up(levels, std::vector<int>(n + 1));
    std::vector<int> depth(n + 1, -1);
    std::queue<int> bfs;
    depth[root] = 0;
    up[0][root] = root;  // 越过根时仍停在根。
    bfs.push(root);
    while (!bfs.empty()) {
        int u = bfs.front();
        bfs.pop();
        for (int v : graph[u]) {
            if (depth[v] != -1) continue;
            depth[v] = depth[u] + 1;
            up[0][v] = u;
            bfs.push(v);
        }
    }
    for (int j = 1; j < levels; ++j) {
        for (int v = 1; v <= n; ++v) {
            up[j][v] = up[j - 1][up[j - 1][v]];
        }
    }

    while (q--) {
        int u, v;
        std::cin >> u >> v;
        if (depth[u] < depth[v]) std::swap(u, v);
        int diff = depth[u] - depth[v];
        for (int j = 0; j < levels; ++j) {
            if (diff & (1 << j)) u = up[j][u];
        }
        if (u != v) {
            // 同步跳到最近共同祖先的下一层，最后再向上一步。
            for (int j = levels - 1; j >= 0; --j) {
                if (up[j][u] != up[j][v]) {
                    u = up[j][u];
                    v = up[j][v];
                }
            }
            u = up[0][u];
        }
        std::cout << u << '\n';
    }
}
