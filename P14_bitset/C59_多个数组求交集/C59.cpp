#include <bitset>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> intersection(vector<vector<int>>& nums) {
        bitset<1001> common;
        common.set();
        for (const auto& row : nums) {
            bitset<1001> current;
            for (int x : row) current.set(x);
            common &= current;
        }
        vector<int> ans;
        for (int x = 1; x <= 1000; ++x) {
            if (common.test(x)) ans.push_back(x);
        }
        return ans;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> nums(n);
    for (auto& row : nums) {
        int m;
        cin >> m;
        row.resize(m);
        for (int& x : row) cin >> x;
    }
    auto ans = Solution().intersection(nums);
    cout << ans.size();
    for (int x : ans) cout << ' ' << x;
    cout << '\n';
}
