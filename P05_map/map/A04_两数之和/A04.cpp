#include <iostream>
#include <map>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        map<int, int> first;
        for (int j = 0; j < static_cast<int>(nums.size()); ++j) {
            int x = nums[j];
            auto it = first.find(target - x);
            if (it != first.end()) return {it->second, j};
            first.try_emplace(x, j);
        }
        return {};  // 题目保证存在解。
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, target;
    cin >> n >> target;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    auto ans = Solution{}.twoSum(nums, target);
    cout << ans[0] << ' ' << ans[1] << '\n';
}
