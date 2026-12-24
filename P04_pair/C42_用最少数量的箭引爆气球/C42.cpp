#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int findMinArrowShots(vector<vector<int>>& points) {
        vector<pair<int, int>> segments;
        for (const auto& item : points) {
            int l = item[0], r = item[1];
            segments.emplace_back(r, l);
        }
        std::sort(segments.begin(), segments.end());

        int count = 0, last = 0;
        for (auto [r, l] : segments) {
            // 还没放过点时 last 不参与判断，负坐标同样适用。
            if (count == 0 || l > last) {
                last = r;
                ++count;
            }
        }
        return count;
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
    cout << Solution{}.findMinArrowShots(a) << '\n';
}
