#include <functional>
#include <iostream>
#include <queue>
#include <vector>
using namespace std;

class KthLargest {
    int limit;
    priority_queue<int, vector<int>, greater<int>> best;

    void keep(int x) {
        best.push(x);
        if (static_cast<int>(best.size()) > limit) best.pop();
    }

public:
    KthLargest(int k, vector<int>& nums) : limit(k) {
        for (int x : nums) keep(x);
    }

    int add(int val) {
        keep(val);
        return best.top();
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k, n, q;
    cin >> k >> n >> q;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    KthLargest stream(k, nums);
    while (q--) {
        int x;
        cin >> x;
        cout << stream.add(x) << '\n';
    }
}
