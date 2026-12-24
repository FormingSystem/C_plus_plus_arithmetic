#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<vector<int>> threeSum(vector<int>& nums) {
        auto& a = nums;
        int n = static_cast<int>(a.size());
        std::sort(a.begin(), a.end());

        vector<vector<int>> answer;
        for (int i = 0; i + 2 < n; ++i) {
            if (i > 0 && a[i] == a[i - 1]) continue;
            if (a[i] > 0) break;
            int left = i + 1, right = n - 1;
            while (left < right) {
                long long sum = 0LL + a[i] + a[left] + a[right];
                if (sum < 0) {
                    ++left;
                } else if (sum > 0) {
                    --right;
                } else {
                    answer.push_back({a[i], a[left], a[right]});
                    // 只跳过这一组已经计过的值，保留原数组的重复元素。
                    int lo = a[left], hi = a[right];
                    while (left < right && a[left] == lo) ++left;
                    while (left < right && a[right] == hi) --right;
                }
            }
        }
        return answer;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    auto answer = Solution{}.threeSum(a);
    cout << answer.size() << '\n';
    for (const auto& row : answer) {
        cout << row[0] << ' ' << row[1] << ' ' << row[2] << '\n';
    }
}
