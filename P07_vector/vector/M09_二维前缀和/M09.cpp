#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;
    // 第 0 行和第 0 列为空前缀。
    vector<vector<long long>> sum(n + 1, vector<long long>(m + 1, 0));
    for (int r = 1; r <= n; ++r) {
        for (int c = 1; c <= m; ++c) {
            long long x;
            cin >> x;
            sum[r][c] = sum[r - 1][c] + sum[r][c - 1]
                      - sum[r - 1][c - 1] + x;
        }
    }

    while (q--) {
        int r1, c1, r2, c2;
        cin >> r1 >> c1 >> r2 >> c2;
        long long answer = sum[r2][c2] - sum[r1 - 1][c2]
                         - sum[r2][c1 - 1] + sum[r1 - 1][c1 - 1];
        cout << answer << '\n';
    }
}
