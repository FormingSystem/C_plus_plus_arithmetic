#include <iostream>
#include <stack>
#include <vector>

class Solution {
public:
    std::vector<int> dailyTemperatures(std::vector<int>& temp) {
        int n = static_cast<int>(temp.size());
        std::vector<int> wait(n, 0);
        std::stack<int> pending;
        for (int i = 0; i < n; ++i) {
            while (!pending.empty() && temp[pending.top()] < temp[i]) {
                int day = pending.top();
                pending.pop();
                wait[day] = i - day;
            }
            pending.push(i);
        }
        return wait;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<int> temp(n);
    for (int& x : temp) std::cin >> x;
    auto answer = Solution{}.dailyTemperatures(temp);

    for (std::size_t i = 0; i < answer.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << answer[i];
    }
    std::cout << '\n';
}
