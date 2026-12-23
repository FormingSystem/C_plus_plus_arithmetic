#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::vector<int>> dist(n, std::vector<int>(m, -1));
    std::queue<std::pair<int, int>> q;
    for (int r = 0; r < n; ++r) {
        std::string row;
        std::cin >> row;
        for (int c = 0; c < m; ++c) {
            if (row[c] == '1') {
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
    for (const auto& row : dist) {
        for (int c = 0; c < m; ++c) {
            if (c) std::cout << ' ';
            std::cout << row[c];
        }
        std::cout << '\n';
    }
}
