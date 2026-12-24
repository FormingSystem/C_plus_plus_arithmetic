#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>
using namespace std;

class Solution {
public:
    int numEquivDominoPairs(vector<vector<int>>& dominoes) {
        vector<pair<int, int>> points;
        for (const auto& card : dominoes) {
            points.emplace_back(min(card[0], card[1]), max(card[0], card[1]));
        }
        std::ranges::sort(points);
        int answer = 0;
        for (int i = 0, n = static_cast<int>(points.size()); i < n; ) {
            int j = i + 1;
            while (j < n && points[j] == points[i]) ++j;
            int count = j - i;
            answer += count * (count - 1) / 2;
            i = j;
        }
        return answer;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<int>> a(n, vector<int>(2));
    for (auto& row : a) cin >> row[0] >> row[1];
    cout << Solution{}.numEquivDominoPairs(a) << '\n';
}
