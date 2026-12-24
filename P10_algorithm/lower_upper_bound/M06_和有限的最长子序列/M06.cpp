#include <algorithm>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<int> answerQueries(vector<int>& nums, vector<int>& queries) {
        std::ranges::sort(nums);
        vector<int> cost{0};
        for (int x : nums) cost.push_back(cost.back() + x);
        vector<int> answer;
        for (int budget : queries) {
            auto it = upper_bound(cost.begin(), cost.end(), budget);
            answer.push_back(static_cast<int>(it - cost.begin()) - 1);
        }
        return answer;
    }
};

// 本地自测入口。提交力扣时只需上面的 Solution 类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n);
    for (int& x : a) cin >> x;
    vector<int> queries(q);
    for (int& x : queries) cin >> x;
    auto answer = Solution{}.answerQueries(a, queries);
    for (size_t i = 0; i < answer.size(); ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';
}
