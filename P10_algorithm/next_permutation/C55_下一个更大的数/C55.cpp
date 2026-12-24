#include <algorithm>
#include <iostream>
#include <limits>
#include <string>
#include <vector>
using namespace std;

class Solution {
public:
    int nextGreaterElement(int n) {
        string s = to_string(n);
        if (!std::ranges::next_permutation(s).found) return -1;
        // 输入至多 10 位，重排后仍可安全转成 long long。
        long long next = stoll(s);
        if (next > numeric_limits<int>::max()) return -1;
        return static_cast<int>(next);
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    cout << Solution{}.nextGreaterElement(n) << '\n';
}
