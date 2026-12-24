#include <iostream>
#include <set>
#include <string>
using namespace std;

class Solution {
public:
    char repeatedCharacter(string s) {
        set<char> seen;
        for (char ch : s)
            if (!seen.insert(ch).second) return ch;
        return '\0';  // 原题保证有重复字母。
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << Solution{}.repeatedCharacter(s) << '\n';
}
