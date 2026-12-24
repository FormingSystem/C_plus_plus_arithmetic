#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class Solution {
public:
    int shortestPath(vector<vector<int>>& grid, int k) {
        struct State { int row, col, used; };
        int n = grid.size(), m = grid[0].size();
        vector<vector<vector<int>>> dist(n, vector<vector<int>>(m, vector<int>(k + 1, -1)));
        queue<State> q;
        dist[0][0][0] = 0;
        q.push({0, 0, 0});

        const int dr[] = {-1, 1, 0, 0};
        const int dc[] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [r, c, used] = q.front();
            q.pop();
            if (r == n - 1 && c == m - 1) {
                return dist[r][c][used];
            }

            for (int i = 0; i < 4; ++i) {
                int nr = r + dr[i], nc = c + dc[i];
                if (nr < 0 || nr >= n || nc < 0 || nc >= m) continue;
                int nextUsed = used + grid[nr][nc];
                if (nextUsed > k || dist[nr][nc][nextUsed] != -1) continue;
                dist[nr][nc][nextUsed] = dist[r][c][used] + 1;
                q.push({nr, nc, nextUsed});
            }
        }
        return -1;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> grid(n, vector<int>(m));
    for (auto& row : grid) for (auto& x : row) cin >> x;
    cout << Solution().shortestPath(grid, k) << '\n';
}
