#include <algorithm>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;

struct Road {
    int u, v, time;
};

struct DSU {
    vector<int> parent, sz;

    explicit DSU(int n) : parent(n + 1), sz(n + 1, 1) {
        iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) parent[x] = find(parent[x]);
        return parent[x];
    }

    bool unite(int u, int v) {
        int a = find(u), b = find(v);
        if (a == b) return false;
        if (sz[a] < sz[b]) swap(a, b);
        parent[b] = a;
        sz[a] += sz[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<Road> roads(m);
    for (Road& e : roads) cin >> e.u >> e.v >> e.time;
    if (n == 1) {
        cout << 0 << '\n';
        return 0;
    }
    sort(roads.begin(), roads.end(), [](const Road& a, const Road& b) {
        return a.time < b.time;
    });

    DSU dsu(n);
    int components = n;
    for (const Road& e : roads) {
        // 自环和已有路线不会减少连通块数。
        if (!dsu.unite(e.u, e.v)) continue;
        if (--components == 1) {
            cout << e.time << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
}
