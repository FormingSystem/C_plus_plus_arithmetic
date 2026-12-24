#include <algorithm>
#include <iostream>
#include <numeric>
#include <tuple>
#include <utility>
#include <vector>

class DSU {
    std::vector<int> parent, size;

public:
    explicit DSU(int n) : parent(n + 1), size(n + 1, 1) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] == x) return x;
        return parent[x] = find(parent[x]);
    }

    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    // 费用作为首关键字，每条无向边只保存一次。
    std::vector<std::tuple<int, int, int>> edges(m);
    for (auto& [w, u, v] : edges) std::cin >> u >> v >> w;
    std::sort(edges.begin(), edges.end());

    DSU dsu(n);
    int used = 0;
    long long total = 0;
    for (auto [w, u, v] : edges) {
        if (!dsu.unite(u, v)) continue;
        total += w;
        if (++used == n - 1) break;
    }
    if (used == n - 1) std::cout << total << '\n';
    else std::cout << "orz\n";
}
