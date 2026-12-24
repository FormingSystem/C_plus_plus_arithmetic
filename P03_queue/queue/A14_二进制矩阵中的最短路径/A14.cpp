#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] || grid[n - 1][n - 1]) return -1;
        vector<vector<int>> dist(n, vector<int>(n, -1));
        queue<pair<int, int>> q;
        dist[0][0] = 1;  // 长度数的是格子，包含起点。
        q.emplace(0, 0);
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int dr = -1; dr <= 1; ++dr) {
                for (int dc = -1; dc <= 1; ++dc) {
                    if (dr == 0 && dc == 0) continue;
                    int nr = r + dr, nc = c + dc;
                    if (nr < 0 || nr >= n || nc < 0 || nc >= n) continue;
                    if (grid[nr][nc] || dist[nr][nc] != -1) continue;
                    dist[nr][nc] = dist[r][c] + 1;
                    q.emplace(nr, nc);
                }
            }
        }
        return dist[n - 1][n - 1];
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> grid(n, vector<int>(n));
    for (auto& row : grid) for (auto& x : row) cin >> x;
    cout << Solution().shortestPathBinaryMatrix(grid) << '\n';
}
