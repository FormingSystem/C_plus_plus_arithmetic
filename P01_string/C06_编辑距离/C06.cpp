#include <algorithm>
#include <iostream>
#include <numeric>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    int minDistance(string s, string t) {
        int n = static_cast<int>(s.size());
        int m = static_cast<int>(t.size());

        vector<int> previous(m + 1), current(m + 1);
        iota(previous.begin(), previous.end(), 0);  // 空源串变成目标前缀。
        for (int i = 1; i <= n; ++i) {
            current[0] = i;
            for (int j = 1; j <= m; ++j) {
                int eraseCost = previous[j] + 1;
                int insertCost = current[j - 1] + 1;
                int alignCost = previous[j - 1] + (s[i - 1] != t[j - 1]);
                current[j] = min({eraseCost, insertCost, alignCost});
            }
            previous.swap(current);  // 算完一整行，才把它变成上一行。
        }
        return previous[m];
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s, t;
    getline(cin, s);
    getline(cin, t);
    cout << Solution{}.minDistance(s, t) << '\n';
}
