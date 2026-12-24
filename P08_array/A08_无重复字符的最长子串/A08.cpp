#include <algorithm>
#include <array>
#include <iostream>
#include <string>

class Solution {
public:
    int lengthOfLongestSubstring(std::string s) {
        std::array<int, 256> last;
        last.fill(-1);
        int left = 0, best = 0;
        for (int r = 0; r < static_cast<int>(s.size()); ++r) {
            unsigned char x = static_cast<unsigned char>(s[r]);
            left = std::max(left, last[x] + 1);
            last[x] = r;
            best = std::max(best, r - left + 1);
        }
        return best;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    std::getline(std::cin, s);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    std::cout << Solution{}.lengthOfLongestSubstring(s) << '\n';
}
