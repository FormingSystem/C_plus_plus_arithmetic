#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<long long> prefix(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        long long x;
        cin >> x;
        prefix[i + 1] = prefix[i] + x;
    }

    // dp[l][r] 是将闭区间 [l,r] 内的所有史莱姆合为一只的最小费用。
    vector<vector<long long>> dp(n, vector<long long>(n, 0));
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            long long total = prefix[r + 1] - prefix[l];
            long long best = 1LL << 60;
            for (int k = l; k < r; ++k) {
                best = min(best, dp[l][k] + dp[k + 1][r] + total);
            }
            dp[l][r] = best;
        }
    }
    cout << dp[0][n - 1] << '\n';
}
