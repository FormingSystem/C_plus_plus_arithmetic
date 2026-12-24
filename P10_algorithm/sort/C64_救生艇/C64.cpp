#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    int numRescueBoats(vector<int>& people, int limit) {
        auto& a = people;
        int n = static_cast<int>(a.size());
        std::sort(a.begin(), a.end());
        int l = 0, r = n - 1, boats = 0;
        while (l <= r) {
            if (l < r && a[l] + a[r] <= limit) ++l;
            --r;
            ++boats;
        }
        return boats;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, limit;
    cin >> n >> limit;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    cout << Solution{}.numRescueBoats(a, limit) << '\n';
}
