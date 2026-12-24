#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int findLengthOfLCIS(vector<int>& nums) {
        int len = 1, best = 1;
        for (int i = 1; i < static_cast<int>(nums.size()); ++i) {
            len = nums[i] > nums[i - 1] ? len + 1 : 1;
            best = max(best, len);
        }
        return best;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    cout << Solution().findLengthOfLCIS(nums) << '\n';
}
