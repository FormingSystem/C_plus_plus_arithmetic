#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int n = grid.size(), m = grid[0].size();
        constexpr int dr[] = {-1, 1, 0, 0};
        constexpr int dc[] = {0, 0, -1, 1};
        std::queue<std::pair<int, int>> q;
        int islands = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] != '1') continue;
                ++islands;
                // 入队时抹掉陆地标记，同一格最多入队一次。
                grid[i][j] = '0';
                q.emplace(i, j);
                while (!q.empty()) {
                    auto [r, c] = q.front();
                    q.pop();
                    for (int d = 0; d < 4; ++d) {
                        int x = r + dr[d], y = c + dc[d];
                        if (x < 0 || x >= n || y < 0 || y >= m) continue;
                        if (grid[x][y] != '1') continue;
                        grid[x][y] = '0';
                        q.emplace(x, y);
                    }
                }
            }
        }
        return islands;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<char>> grid(n, vector<char>(m));
    for (auto& row : grid) for (auto& x : row) cin >> x;
    cout << Solution().numIslands(grid) << '\n';
}
