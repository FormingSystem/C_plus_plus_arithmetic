#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> price(n);
    for (int& x : price) cin >> x;
    sort(price.begin(), price.end());

    vector<long long> cost(n + 1, 0);
    for (int i = 0; i < n; ++i) cost[i + 1] = cost[i] + price[i];

    while (q--) {
        long long budget;
        cin >> budget;
        // 取最后一个不超过预算的位置，保留所有零价物品。
        auto it = upper_bound(cost.begin(), cost.end(), budget);
        int k = static_cast<int>(it - cost.begin()) - 1;
        cout << k << ' ' << cost[k] << '\n';
    }
}
