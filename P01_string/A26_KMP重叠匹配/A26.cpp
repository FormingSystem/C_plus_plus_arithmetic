#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, p;
    cin >> s >> p;
    int m = static_cast<int>(p.size());

    // pi[i] 是 p[0..i] 的最长相等真前后缀长度。
    vector<int> pi(m, 0);
    for (int i = 1, j = 0; i < m; ++i) {
        while (j > 0 && p[i] != p[j]) j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }

    int matches = 0, j = 0;
    for (char c : s) {
        while (j > 0 && c != p[j]) j = pi[j - 1];
        if (c == p[j]) ++j;
        if (j == m) {
            ++matches;
            j = pi[m - 1];  // 下一次匹配可从这次匹配内部开始。
        }
    }
    cout << matches << '\n';
}
