#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> findClosestElements(vector<int>& arr, int k, int x) {
        auto middle = std::lower_bound(arr.begin(), arr.end(), x);
        int right = static_cast<int>(middle - arr.begin());
        int left = right - 1;
        int n = static_cast<int>(arr.size());
        // 已选元素构成开区间 (left, right)。相同距离优先较小值。
        for (int i = 0; i < k; ++i) {
            if (left < 0) ++right;
            else if (right == n || x - arr[left] <= arr[right] - x) --left;
            else ++right;
        }
        return vector<int>(arr.begin() + (left + 1), arr.begin() + right);
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, x;
    cin >> n >> k >> x;
    vector<int> a(n);
    for (int& v : a) cin >> v;
    auto answer = Solution{}.findClosestElements(a, k, x);
    for (size_t i = 0; i < answer.size(); ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';
}
