#include <algorithm>
#include <iostream>
#include <stack>
#include <utility>
#include <vector>

class Solution {
public:
    int largestRectangleArea(std::vector<int>& heights) {
        int n = static_cast<int>(heights.size());
        std::stack<std::pair<int, int>> pending;  // 最早左端、高度
        int best = 0;
        for (int i = 0; i <= n; ++i) {
            int h = i < n ? heights[i] : 0;
            int start = i;
            while (!pending.empty() && pending.top().second >= h) {
                auto [left, height] = pending.top();
                pending.pop();
                best = std::max(best, height * (i - left));
                start = left;
            }
            if (h > 0) pending.emplace(start, h);
        }
        return best;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> heights(n);
    for (int& h : heights) std::cin >> h;
    std::cout << Solution{}.largestRectangleArea(heights) << '\n';
}
