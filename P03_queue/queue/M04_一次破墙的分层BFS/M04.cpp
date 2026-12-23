#include <array>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct State {
    int row, col, used;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<string> grid(n);
    for (string& row : grid) cin >> row;

    // 最后一维为 0 时仍有通行证，为 1 时已经用过。
    vector<vector<array<int, 2>>> dist(
        n, vector<array<int, 2>>(m, {-1, -1}));
    queue<State> q;
    dist[0][0][0] = 0;
    q.push({0, 0, 0});

    const int dr[] = {-1, 1, 0, 0};
    const int dc[] = {0, 0, -1, 1};
    while (!q.empty()) {
        auto [r, c, used] = q.front();
        q.pop();
        if (r == n - 1 && c == m - 1) {
            cout << dist[r][c][used] << '\n';
            return 0;
        }

        for (int i = 0; i < 4; ++i) {
            int nr = r + dr[i], nc = c + dc[i];
            if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
            int nextUsed = used + (grid[nr][nc] == '#');
            if (nextUsed > 1 || dist[nr][nc][nextUsed] != -1) continue;
            dist[nr][nc][nextUsed] = dist[r][c][used] + 1;
            q.push({nr, nc, nextUsed});
        }
    }
    cout << -1 << '\n';
}
