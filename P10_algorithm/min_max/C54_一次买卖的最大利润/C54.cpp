#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int maxProfit(vector<int>& prices) {
        int low = prices.front(), best = 0;
        for (size_t i = 1; i < prices.size(); ++i) {
            int price = prices[i];
            best = std::max(best, price - low);
            low = std::min(low, price);
        }
        return best;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << Solution{}.maxProfit(a) << '\n';
}
