#include <iostream>
#include <map>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int& x : a) cin >> x;

    map<int, int> freq;
    int left = 0, kinds = 0;
    int bestLen = n + 1, bestLeft = -1;
    for (int right = 0; right < n; ++right) {
        if (++freq[a[right]] == 1) ++kinds;
        while (kinds >= k) {
            int len = right - left + 1;
            if (len < bestLen) {
                bestLen = len;
                bestLeft = left;
            }
            // 最后一份移出时，频道种类才会减少。
            if (--freq[a[left]] == 0) --kinds;
            ++left;
        }
    }

    if (bestLeft < 0) cout << -1 << '\n';
    else cout << bestLeft + 1 << ' ' << bestLeft + bestLen << '\n';
}
