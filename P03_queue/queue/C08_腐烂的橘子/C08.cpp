#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int n = grid.size(), m = grid[0].size();
        std::queue<std::pair<int, int>> q;
        int fresh = 0;
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < m; ++j) {
                if (grid[i][j] == 2) q.emplace(i, j);
                else if (grid[i][j] == 1) ++fresh;
            }
        }

        constexpr int dr[] = {-1, 1, 0, 0};
        constexpr int dc[] = {0, 0, -1, 1};
        int minutes = 0;
        while (fresh > 0 && !q.empty()) {
            // 只处理这一分钟开始时的队列，新入队的留到下一分钟。
            int layer = static_cast<int>(q.size());
            ++minutes;
            while (layer-- > 0) {
                auto [r, c] = q.front();
                q.pop();
                for (int d = 0; d < 4; ++d) {
                    int x = r + dr[d], y = c + dc[d];
                    if (x < 0 || x >= n || y < 0 || y >= m) continue;
                    if (grid[x][y] != 1) continue;
                    grid[x][y] = 2;
                    --fresh;
                    q.emplace(x, y);
                }
            }
        }
        return fresh == 0 ? minutes : -1;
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
    cout << Solution().orangesRotting(grid) << '\n';
}
