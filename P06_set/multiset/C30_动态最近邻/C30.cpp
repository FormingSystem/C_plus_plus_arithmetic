#include <iostream>
#include <set>
#include <vector>
using namespace std;

class Solution {
public:
    bool containsNearbyAlmostDuplicate(vector<int>& nums, int indexDiff, int valueDiff) {
        multiset<long long> values;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            long long x = nums[i];
            auto it = values.lower_bound(x - valueDiff);
            if (it != values.end() && *it <= x + valueDiff) return true;
            values.insert(x);
            if (i >= indexDiff) values.erase(values.find(nums[i - indexDiff]));
        }
        return false;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, distances, gap;
    cin >> n >> distances >> gap;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << (Solution{}.containsNearbyAlmostDuplicate(a, distances, gap) ? "YES" : "NO") << '\n';
}
