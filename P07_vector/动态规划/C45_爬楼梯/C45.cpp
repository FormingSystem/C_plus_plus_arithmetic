#include <iostream>
#include <vector>

class Solution {
public:
    int climbStairs(int n) {
        std::vector<int> ways(n + 1, 0);
        ways[0] = ways[1] = 1;
        for (int i = 2; i <= n; ++i) ways[i] = ways[i - 1] + ways[i - 2];
        return ways[n];
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::cout << Solution{}.climbStairs(n) << '\n';
}
