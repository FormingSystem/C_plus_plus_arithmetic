#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> h(n);
    for (int& x : h) cin >> x;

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
    cout << water << '\n';
}
