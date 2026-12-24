#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> searchRange(vector<int>& nums, int target) {
        auto [lo, hi] = std::ranges::equal_range(nums, target);
        if (lo == hi) return {-1, -1};
        return {static_cast<int>(lo - nums.begin()),
                static_cast<int>(hi - nums.begin()) - 1};
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, target;
    cin >> n >> target;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto answer = Solution{}.searchRange(a, target);
    for (size_t i = 0; i < answer.size(); ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';
}
