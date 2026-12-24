#include <iostream>
#include <vector>

class Solution {
public:
    std::vector<std::vector<int>> combine(int n, int k) {
        std::vector<int> path;
        std::vector<std::vector<int>> result;
        auto search = [&](auto&& self, int first) -> void {
            int need = k - static_cast<int>(path.size());
            if (need == 0) {
                result.push_back(path);
                return;
            }
            // 还需 need 个数，最后一个可行的起点是 n - need + 1。
            for (int x = first; x <= n - need + 1; ++x) {
                path.push_back(x);
                self(self, x + 1);
                path.pop_back();
            }
        };
        search(search, 1);
        return result;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, k;
    std::cin >> n >> k;
    for (const auto& answer : Solution{}.combine(n, k)) {
        for (std::size_t i = 0; i < answer.size(); ++i) {
            if (i) std::cout << ' ';
            std::cout << answer[i];
        }
        std::cout << '\n';
    }
}
