#include <deque>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(vector<int>& nums, int k) {
        int n = nums.size();
        deque<int> q;
        vector<int> ans;
        for (int i = 0; i < n; ++i) {
            int left = i - k + 1;
            while (!q.empty() && q.front() < left) q.pop_front();
            // 值相同时保留新下标，它离开窗口更晚。
            while (!q.empty() && nums[q.back()] <= nums[i]) q.pop_back();
            q.push_back(i);
            if (left >= 0) ans.push_back(nums[q.front()]);
        }
        return ans;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;

    auto ans = Solution().maxSlidingWindow(nums, k);
    for (int i = 0; i <= n - k; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
}
