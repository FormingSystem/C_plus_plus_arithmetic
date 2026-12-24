#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> merge(vector<vector<int>>& intervals) {
        vector<pair<int, int>> ranges;
        for (const auto& item : intervals) ranges.emplace_back(item[0], item[1]);
        sort(ranges.begin(), ranges.end());

        vector<pair<int, int>> merged;
        for (auto [l, r] : ranges) {
            if (merged.empty() || l > merged.back().second) {
                merged.emplace_back(l, r);
            } else {
                // 闭区间在端点相遇时也合并。被包含的区间不能缩短旧右端。
                merged.back().second = max(merged.back().second, r);
            }
        }
        vector<vector<int>> answer;
        for (auto [l, r] : merged) answer.push_back({l, r});
        return answer;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& row : a) cin >> row[0] >> row[1];
    auto answer = Solution{}.merge(a);
    cout << answer.size() << '\n';
    for (const auto& row : answer) cout << row[0] << ' ' << row[1] << '\n';
}
