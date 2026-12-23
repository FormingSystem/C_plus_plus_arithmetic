#include <iostream>
#include <stack>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> temp(n), wait(n, 0);
    std::stack<int> pending;
    for (int i = 0; i < n; ++i) {
        std::cin >> temp[i];
        // 尚未等到升温的日子按气温从栈底到栈顶非递增排列。
        while (!pending.empty() && temp[pending.top()] < temp[i]) {
            int day = pending.top();
            pending.pop();
            wait[day] = i - day;
        }
        pending.push(i);
    }

    for (int i = 0; i < n; ++i) {
        if (i > 0) std::cout << ' ';
        std::cout << wait[i];
    }
    std::cout << '\n';
}
