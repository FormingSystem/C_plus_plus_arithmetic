#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class Solution {
public:
    int longestCommonSubsequence(std::string s, std::string t) {
        if (s.size() < t.size()) s.swap(t);
        std::vector<int> dp(t.size() + 1, 0);

        for (char c : s) {
            int diagonal = 0;  // 上一行第 0 列
            for (std::size_t j = 1; j <= t.size(); ++j) {
                int above = dp[j];  // 改写前保留上一行第 j 列
                if (c == t[j - 1]) dp[j] = diagonal + 1;
                else dp[j] = std::max(above, dp[j - 1]);
                diagonal = above;
            }
        }
        return dp.back();
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s, t;
    std::cin >> s >> t;
    std::cout << Solution{}.longestCommonSubsequence(s, t) << '\n';
}
