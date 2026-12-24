#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int trap(vector<int>& height) {
        const auto& h = height;
        int n = static_cast<int>(h.size());
        int left = 0, right = n - 1;
        int leftMax = 0, rightMax = 0;
        long long water = 0;
        // [left, right] 中的列还没有计入答案。
        while (left <= right) {
            leftMax = max(leftMax, h[left]);
            rightMax = max(rightMax, h[right]);
            if (leftMax <= rightMax) {
                water += leftMax - h[left];
                ++left;
            } else {
                water += rightMax - h[right];
                --right;
            }
        }
        return static_cast<int>(water);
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
    cout << Solution{}.trap(a) << '\n';
}
