#include <deque>
#include <iostream>
#include <tuple>
#include <vector>
using namespace std;

class Solution {
public:
    int minimumObstacles(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        vector<vector<int>> dist(n, vector<int>(m, n * m + 1));
        deque<tuple<int, int, int>> q;
        dist[0][0] = 0;
        q.emplace_back(0, 0, 0);
        constexpr int dr[] = {-1, 1, 0, 0};
        constexpr int dc[] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [cost, r, c] = q.front();
            q.pop_front();
            if (cost != dist[r][c]) continue;
            if (r == n - 1 && c == m - 1) return cost;
            for (int i = 0; i < 4; ++i) {
                int x = r + dr[i], y = c + dc[i];
                if (x < 0 || x >= n || y < 0 || y >= m) continue;
                int next = cost + grid[x][y];
                if (next >= dist[x][y]) continue;
                dist[x][y] = next;
                if (grid[x][y] == 0) q.emplace_front(next, x, y);
                else q.emplace_back(next, x, y);
            }
        }
        return dist[n - 1][m - 1];
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> grid(n, vector<int>(m));
    for (auto& row : grid) for (auto& x : row) cin >> x;
    cout << Solution().minimumObstacles(grid) << '\n';
}
