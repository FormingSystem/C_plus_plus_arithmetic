#include <cctype>
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    bool isPalindrome(string s) {
        std::string clean;
        for (unsigned char ch : s) {
            if (std::isalnum(ch)) {
                clean.push_back(static_cast<char>(std::tolower(ch)));
            }
        }

        int left = 0, right = static_cast<int>(clean.size()) - 1;
        while (left < right) {
            if (clean[left] != clean[right]) return false;
            ++left;
            --right;
        }
        return true;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    getline(cin, s);
    cout << (Solution{}.isPalindrome(s) ? "YES" : "NO") << '\n';
}
