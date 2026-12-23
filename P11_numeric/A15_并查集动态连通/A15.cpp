#include <iostream>
#include <numeric>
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
        return parent[x] = find(parent[x]);  // 路径压缩
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (size[a] < size[b]) std::swap(a, b);
        parent[b] = a;  // 只把较小的整棵树挂到较大树的根上。
        size[a] += size[b];
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    DSU dsu(n);
    while (q--) {
        int op, u, v;
        std::cin >> op >> u >> v;
        if (op == 1) dsu.unite(u, v);
        else std::cout << (dsu.find(u) == dsu.find(v) ? "Yes" : "No") << '\n';
    }
}
