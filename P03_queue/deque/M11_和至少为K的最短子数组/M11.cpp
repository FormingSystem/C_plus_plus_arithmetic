#include <algorithm>
#include <deque>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int shortestSubarray(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> prefix(n + 1, 0);
        for (int i = 1; i <= n; ++i) prefix[i] = prefix[i - 1] + nums[i - 1];
        int best = n + 1;
        deque<int> candidates;
        for (int r = 0; r <= n; ++r) {
            // 已达标的左端以后只能生成更长的区间。
            while (!candidates.empty() && prefix[r] - prefix[candidates.front()] >= k) {
                best = min(best, r - candidates.front());
                candidates.pop_front();
            }
            // 新下标更晚且前缀和不大于旧下标，旧下标就失去优势。
            while (!candidates.empty() && prefix[candidates.back()] >= prefix[r]) {
                candidates.pop_back();
            }
            candidates.push_back(r);
        }
        return best == n + 1 ? -1 : best;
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
    cout << Solution().shortestSubarray(nums, k) << '\n';
}
