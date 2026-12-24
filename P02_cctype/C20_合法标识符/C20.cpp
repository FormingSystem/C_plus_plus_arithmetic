#include <cctype>
#include <iostream>
#include <string>
using namespace std;

class Solution {
public:
    bool isValid(string word) {
        if (word.size() < 3) return false;
        bool vowel = false, consonant = false;
        for (unsigned char ch : word) {
            if (std::isdigit(ch)) continue;
            if (!std::isalpha(ch)) return false;
            char c = static_cast<char>(std::tolower(ch));
            if (string("aeiou").find(c) != string::npos) vowel = true;
            else consonant = true;
        }
        return vowel && consonant;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    cout << (Solution{}.isValid(s) ? "YES" : "NO") << '\n';
}
