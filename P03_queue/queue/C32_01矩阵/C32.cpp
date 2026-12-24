#include <iostream>
#include <queue>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int n = mat.size(), m = mat[0].size();
        std::vector<std::vector<int>> dist(n, std::vector<int>(m, -1));
        std::queue<std::pair<int, int>> q;
        for (int r = 0; r < n; ++r) {
            for (int c = 0; c < m; ++c) {
                if (mat[r][c] == 0) {
                    dist[r][c] = 0;
                    q.emplace(r, c);
                }
            }
        }

        constexpr int dr[] = {-1, 1, 0, 0};
        constexpr int dc[] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();
            for (int d = 0; d < 4; ++d) {
                int x = r + dr[d], y = c + dc[d];
                if (x < 0 || x >= n || y < 0 || y >= m) continue;
                if (dist[x][y] != -1) continue;
                dist[x][y] = dist[r][c] + 1;
                q.emplace(x, y);
            }
        }
        return dist;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> mat(n, vector<int>(m));
    for (auto& row : mat) for (auto& x : row) cin >> x;

    auto dist = Solution().updateMatrix(mat);
    for (const auto& row : dist) {
        for (int c = 0; c < m; ++c) {
            if (c) cout << ' ';
            cout << row[c];
        }
        cout << '\n';
    }
}
