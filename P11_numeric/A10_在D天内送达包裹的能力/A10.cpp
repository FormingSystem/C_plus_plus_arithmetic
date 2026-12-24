#include <algorithm>
#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class Solution {
public:
    int shipWithinDays(vector<int>& weights, int days) {
        // 搜索下界已经保证单个包裹能装下。
        auto feasible = [&](long long capacity) {
            int used = 1;
            long long load = 0;
            for (int w : weights) {
                if (load + w > capacity) {
                    if (++used > days) return false;
                    load = 0;
                }
                load += w;
            }
            return true;
        };

        long long lo = std::ranges::max(weights);
        long long hi = std::accumulate(weights.begin(), weights.end(), 0LL);
        while (lo < hi) {
            long long mid = std::midpoint(lo, hi);
            if (feasible(mid)) hi = mid;
            else lo = mid + 1;
        }
        return static_cast<int>(lo);
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, days;
    cin >> n >> days;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << Solution{}.shipWithinDays(a, days) << '\n';
}
