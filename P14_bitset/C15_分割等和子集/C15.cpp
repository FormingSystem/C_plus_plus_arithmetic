#include <bitset>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class Solution {
public:
    bool canPartition(vector<int>& nums) {
        int sum = std::accumulate(nums.begin(), nums.end(), 0);
        if (sum % 2 != 0) {
            return false;
        }

        std::bitset<10001> can;  // 总和至多 20000，目标最远在第 10000 位。
        can.set(0);
        for (int x : nums) {
            can |= can << x;  // 用旧状态生成选 x 的结果，同时保留不选的结果。
        }
        return can.test(sum / 2);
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
    cout << (Solution().canPartition(nums) ? "YES" : "NO") << '\n';
}
