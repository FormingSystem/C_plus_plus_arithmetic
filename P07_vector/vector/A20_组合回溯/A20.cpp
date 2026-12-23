#include <iostream>
#include <vector>

int n, k;
std::vector<int> path;

void search(int first) {
    int need = k - static_cast<int>(path.size());
    if (need == 0) {
        for (int i = 0; i < k; ++i) {
            if (i > 0) std::cout << ' ';
            std::cout << path[i];
        }
        std::cout << '\n';
        return;
    }

    // 选中 x 后还需 need - 1 人，剩余 n - x 个编号必须够用。
    for (int x = first; x <= n - need + 1; ++x) {
        path.push_back(x);
        search(x + 1);
        path.pop_back();  // 恢复进入本次循环之前的名单
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    if (!(std::cin >> n >> k)) return 0;
    search(1);
}
