#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<int>> next(n + 1);
    std::vector<int> indegree(n + 1, 0), order;
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::cin >> u >> v;
        next[u].push_back(v);
        ++indegree[v];
    }

    std::priority_queue<int, std::vector<int>, std::greater<int>> ready;
    for (int i = 1; i <= n; ++i) {
        if (indegree[i] == 0) ready.push(i);
    }
    while (!ready.empty()) {
        int u = ready.top();
        ready.pop();
        order.push_back(u);
        for (int v : next[u]) {
            if (--indegree[v] == 0) ready.push(v);
        }
    }

    // 有环时不能把已经排出的前缀打印出来。
    if (static_cast<int>(order.size()) != n) {
        std::cout << -1 << '\n';
        return 0;
    }
    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << order[i];
    }
    std::cout << '\n';
}
