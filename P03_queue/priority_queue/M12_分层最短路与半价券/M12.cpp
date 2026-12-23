#include <algorithm>
#include <array>
#include <functional>
#include <iostream>
#include <queue>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> graph(n + 1);
    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        graph[u].push_back({v, w});
    }

    const long long INF = 1LL << 60;
    vector<array<long long, 2>> dist(n + 1, {INF, INF});
    using State = tuple<long long, int, int>;  // 费用、站点、是否已经用券
    priority_queue<State, vector<State>, greater<State>> pq;
    dist[1][0] = 0;
    pq.emplace(0, 1, 0);

    auto relax = [&](int v, int used, long long cost) {
        if (cost < dist[v][used]) {
            dist[v][used] = cost;
            pq.emplace(cost, v, used);
        }
    };

    while (!pq.empty()) {
        auto [d, u, used] = pq.top();
        pq.pop();
        if (d != dist[u][used]) continue;
        for (auto [v, w] : graph[u]) {
            relax(v, used, d + w);
            if (!used) relax(v, 1, d + w / 2);
        }
    }

    long long answer = min(dist[n][0], dist[n][1]);
    cout << (answer == INF ? -1 : answer) << '\n';
}
