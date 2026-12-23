#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<pair<int, int>> ranges(n);
    for (auto& [l, r] : ranges) cin >> l >> r;
    sort(ranges.begin(), ranges.end());

    vector<pair<int, int>> merged;
    for (auto [l, r] : ranges) {
        if (merged.empty() || l > merged.back().second) {
            merged.emplace_back(l, r);
        } else {
            // 闭区间在端点相遇时也合并。被包含的区间不能缩短旧右端。
            merged.back().second = max(merged.back().second, r);
        }
    }

    cout << merged.size() << '\n';
    for (auto [l, r] : merged) cout << l << ' ' << r << '\n';
}
