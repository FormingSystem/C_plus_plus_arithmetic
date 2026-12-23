#include <iostream>
#include <queue>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<int>> grid(n, std::vector<int>(m));
    std::queue<std::pair<int, int>> q;
    int fresh = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            std::cin >> grid[i][j];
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
    std::cout << (fresh == 0 ? minutes : -1) << '\n';
}
