#include <array>
#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s, t;
    cin >> s >> t;
    const int n = static_cast<int>(s.size());
    array<int, 128> need{};  // 目标次数减窗口次数，负数表示有富余。
    for (unsigned char c : t) ++need[c];
    int missing = static_cast<int>(t.size());
    int left = 0, bestLeft = -1, bestLen = n + 1;

    for (int right = 0; right < n; ++right) {
        unsigned char in = s[right];
        if (need[in] > 0) --missing;
        --need[in];

        while (missing == 0) {
            int len = right - left + 1;
            if (len < bestLen) {
                bestLeft = left;
                bestLen = len;
            }
            unsigned char out = s[left++];
            ++need[out];
            if (need[out] > 0) ++missing;
        }
    }

    if (bestLeft < 0) cout << -1 << '\n';
    else cout << s.substr(bestLeft, bestLen) << '\n';
}
