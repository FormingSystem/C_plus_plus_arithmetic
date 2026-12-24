#include <array>
#include <iostream>
#include <string>
#include <vector>

class Solution {
public:
    std::vector<int> findAnagrams(std::string s, std::string p) {
        std::array<int, 26> need{}, window{};
        for (char ch : p) ++need[ch - 'a'];
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(p.size());
        std::vector<int> answer;
        for (int r = 0; r < n; ++r) {
            ++window[s[r] - 'a'];
            if (r >= m) --window[s[r - m] - 'a'];
            if (r + 1 >= m && window == need) answer.push_back(r + 1 - m);
        }
        return answer;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s, p;
    std::cin >> s >> p;
    auto answer = Solution{}.findAnagrams(s, p);
    if (answer.empty()) std::cout << -1;

    for (std::size_t i = 0; i < answer.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << answer[i];
    }
    std::cout << '\n';
}
