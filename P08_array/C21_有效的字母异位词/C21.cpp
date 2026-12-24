#include <array>
#include <iostream>
#include <string>

class Solution {
public:
    bool isAnagram(std::string s, std::string t) {
        std::array<int, 26> delta{};
        for (char ch : s) ++delta[ch - 'a'];
        for (char ch : t) --delta[ch - 'a'];
        for (int value : delta) {
            if (value != 0) return false;
        }
        return true;
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s, t;
    std::cin >> s >> t;
    std::cout << (Solution{}.isAnagram(s, t) ? "YES" : "NO") << '\n';
}
