#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m, q;
    if (!(std::cin >> n >> m >> q)) return 0;
    constexpr long long inf = 1LL << 60;
    std::vector<std::vector<long long>> dist(n + 1, std::vector<long long>(n + 1, inf));
    for (int i = 1; i <= n; ++i) dist[i][i] = 0;
    for (int e = 0; e < m; ++e) {
        int u, v;
        long long w;
        std::cin >> u >> v >> w;
        dist[v][u] = dist[u][v] = std::min(dist[u][v], w);
    }

    // 第 k 轮结束后，只允许 1..k 作为路径的内部站点。
    for (int k = 1; k <= n; ++k) {
        for (int i = 1; i <= n; ++i) {
            if (dist[i][k] == inf) continue;
            for (int j = 1; j <= n; ++j) {
                if (dist[k][j] == inf) continue;
                dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
            }
        }
    }
    while (q--) {
        int a, b;
        std::cin >> a >> b;
        std::cout << (dist[a][b] == inf ? -1 : dist[a][b]) << '\n';
    }
}
