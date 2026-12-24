#include <iomanip>
#include <iostream>
#include <iterator>
#include <set>
#include <vector>
using namespace std;

struct Median {
    multiset<int> low, high;

    void balance() {
        // low 含较小的一半。总数为奇数时 low 多一个元素。
        while (low.size() > high.size() + 1) {
            auto it = prev(low.end());
            high.insert(*it);
            low.erase(it);
        }
        while (low.size() < high.size()) {
            auto it = high.begin();
            low.insert(*it);
            high.erase(it);
        }
    }

    void add(int x) {
        if (low.empty() || x <= *low.rbegin()) low.insert(x);
        else high.insert(x);
        balance();
    }

    void removeOne(int x) {
        // 一次只删除一个副本，不能用 erase(x)。
        auto it = low.find(x);
        if (it != low.end()) low.erase(it);
        else high.erase(high.find(x));
        balance();
    }

    double value() const {
        if (low.size() != high.size()) return *low.rbegin();
        return (static_cast<double>(*low.rbegin()) + *high.begin()) / 2;
    }
};

class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        Median window;
        vector<double> result;
        for (int i = 0; i < static_cast<int>(nums.size()); ++i) {
            if (i >= k) window.removeOne(nums[i-k]);
            window.add(nums[i]);
            if (i >= k - 1) result.push_back(window.value());
        }
        return result;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> nums(n);
    for (int& x : nums) cin >> x;
    auto result = Solution{}.medianSlidingWindow(nums, k);
    cout << setprecision(16);
    for (size_t i = 0; i < result.size(); ++i) {
        if (i) cout << ' ';
        cout << result[i];
    }
    cout << '\n';
}
