#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int ending = nums.front(), best = ending;
        for (size_t i = 1; i < nums.size(); ++i) {
            int x = nums[i];
            ending = max(x, ending + x);
            best = max(best, ending);
        }
        return best;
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
    cout << Solution{}.maxSubArray(a) << '\n';
}
