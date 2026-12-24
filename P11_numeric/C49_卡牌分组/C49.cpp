#include <iostream>
#include <numeric>
#include <vector>
using namespace std;

class Solution {
public:
    bool hasGroupsSizeX(vector<int>& deck) {
        vector<int> counts(10000);
        for (int card : deck) ++counts[card];
        int g = 0;
        for (int x : counts) {
            g = std::gcd(g, x);
            if (g == 1) return false;
        }
        return g >= 2;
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
    cout << boolalpha << Solution{}.hasGroupsSizeX(a) << '\n';
}
