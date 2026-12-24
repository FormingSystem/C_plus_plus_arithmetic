#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    bool rotateString(string s, string t) {
        if (s.size() != t.size()) return false;
        string doubled = s + s;
        return doubled.find(t) != string::npos;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    cin >> s >> t;
    cout << (Solution{}.rotateString(s, t) ? "YES" : "NO") << '\n';
}
