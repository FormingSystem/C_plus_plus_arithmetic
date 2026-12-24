#include <iostream>
#include <map>
#include <string>
using namespace std;

class Solution {
public:
    bool isIsomorphic(string s, string t) {
        std::map<char, char> forwardMap, reverseMap;
        for (std::size_t i = 0; i < s.size(); ++i) {
            char a = s[i], b = t[i];
            auto f = forwardMap.find(a);
            auto r = reverseMap.find(b);
            if ((f != forwardMap.end() && f->second != b) ||
                (r != reverseMap.end() && r->second != a)) return false;
            forwardMap.emplace(a, b);
            reverseMap.emplace(b, a);
        }
        return true;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    getline(cin, s);
    getline(cin, t);
    cout << (Solution{}.isIsomorphic(s, t) ? "YES" : "NO") << '\n';
}
