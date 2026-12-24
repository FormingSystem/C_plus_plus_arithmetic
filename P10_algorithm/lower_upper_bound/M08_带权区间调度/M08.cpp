#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
    struct Booking {
        int start, finish, profit;
    };

public:
    int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
        int n = static_cast<int>(profit.size());
        vector<Booking> a(n);
        for (int i = 0; i < n; ++i) a[i] = {startTime[i], endTime[i], profit[i]};
        sort(a.begin(), a.end(), [](const Booking& x, const Booking& y) {
            if (x.finish != y.finish) return x.finish < y.finish;
            return x.start < y.start;
        });

        vector<int> ends(n);
        vector<int> dp(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            // 已处理的前 i 份中，恰好有 p 份在本次开始前或开始时结束。
            auto it = upper_bound(ends.begin(), ends.begin() + i, a[i].start);
            int p = static_cast<int>(it - ends.begin());
            dp[i + 1] = max(dp[i], dp[p] + a[i].profit);
            ends[i] = a[i].finish;
        }
        return dp[n];
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> start(n), finish(n), profit(n);
    for (int i = 0; i < n; ++i) cin >> start[i] >> finish[i] >> profit[i];
    cout << Solution{}.jobScheduling(start, finish, profit) << '\n';
}
