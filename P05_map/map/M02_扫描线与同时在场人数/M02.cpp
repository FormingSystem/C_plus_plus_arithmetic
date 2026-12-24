#include <algorithm>
#include <iostream>
#include <map>
#include <vector>
using namespace std;

class Solution {
public:
    int minGroups(vector<vector<int>>& intervals) {
        map<int, int> delta;
        for (const auto& seg : intervals) {
            ++delta[seg[0]];
            --delta[seg[1] + 1];
        }
        int active = 0, best = 0;
        for (const auto& [position, change] : delta) {
            active += change;
            best = max(best, active);
        }
        return best;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> intervals(n, vector<int>(2));
    for (auto& seg : intervals) cin >> seg[0] >> seg[1];
    cout << Solution{}.minGroups(intervals) << '\n';
}
