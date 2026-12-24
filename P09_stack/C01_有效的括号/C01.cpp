#include <iostream>
#include <stack>
#include <string>

class Solution {
public:
    bool isValid(std::string s) {
        std::stack<char> pending;
        for (char c : s) {
            if (c == '(' || c == '[' || c == '{') {
                pending.push(c);
                continue;
            }
            char want = c == ')' ? '(' : (c == ']' ? '[' : '{');
            if (pending.empty() || pending.top() != want) return false;
            pending.pop();
        }
        return pending.empty();
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    std::cin >> s;
    std::cout << (Solution{}.isValid(s) ? "YES" : "NO") << '\n';
}
