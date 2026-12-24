#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class Solution {
public:
    int pivotIndex(vector<int>& nums) {
        const auto& a = nums;
        int n = static_cast<int>(a.size());
        long long total = std::accumulate(a.begin(), a.end(), 0LL);
        long long left = 0;
        for (int i = 0; i < n; ++i) {
            long long right = total - left - a[i];
            if (left == right) return i;
            left += a[i];
        }
        return -1;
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
    cout << Solution{}.pivotIndex(a) << '\n';
}
