#include <iostream>
#include <vector>

class NumMatrix {
    std::vector<std::vector<long long>> sum;

public:
    NumMatrix(std::vector<std::vector<int>>& matrix) {
        int n = static_cast<int>(matrix.size());
        int m = static_cast<int>(matrix[0].size());
        sum.assign(n + 1, std::vector<long long>(m + 1, 0));
        for (int r = 1; r <= n; ++r) {
            for (int c = 1; c <= m; ++c) {
                sum[r][c] = sum[r - 1][c] + sum[r][c - 1]
                          - sum[r - 1][c - 1] + matrix[r - 1][c - 1];
            }
        }
    }

    // 用 64 位保留整个约束范围内的精确结果。
    long long sumWide(int r1, int c1, int r2, int c2) const {
        return sum[r2 + 1][c2 + 1] - sum[r1][c2 + 1]
             - sum[r2 + 1][c1] + sum[r1][c1];
    }

    int sumRegion(int row1, int col1, int row2, int col2) {
        return static_cast<int>(sumWide(row1, col1, row2, col2));
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m, q;
    std::cin >> n >> m >> q;
    std::vector<std::vector<int>> matrix(n, std::vector<int>(m));
    for (auto& row : matrix) for (int& x : row) std::cin >> x;
    NumMatrix prefix(matrix);
    while (q--) {
        int r1, c1, r2, c2;
        std::cin >> r1 >> c1 >> r2 >> c2;
        std::cout << prefix.sumWide(r1, c1, r2, c2) << '\n';
    }
}
