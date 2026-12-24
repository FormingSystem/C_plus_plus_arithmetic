#include <bitset>
#include <iostream>
#include <vector>
using namespace std;

class Solution {
public:
    vector<bool> checkIfPrerequisite(int numCourses, vector<vector<int>>& prerequisites,
                                     vector<vector<int>>& queries) {
        vector<bitset<100>> reach(numCourses);
        for (const auto& p : prerequisites) reach[p[0]].set(p[1]);
        for (int k = 0; k < numCourses; ++k) {
            for (int i = 0; i < numCourses; ++i) {
                if (reach[i].test(k)) reach[i] |= reach[k];
            }
        }
        vector<bool> ans;
        for (const auto& p : queries) ans.push_back(reach[p[0]].test(p[1]));
        return ans;
    }
};

// 本地标准输入输出适配。力扣提交时保留上方的类。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, q;
    cin >> n >> m >> q;
    vector<vector<int>> edges(m, vector<int>(2)), queries(q, vector<int>(2));
    for (auto& e : edges) cin >> e[0] >> e[1];
    for (auto& p : queries) cin >> p[0] >> p[1];
    for (bool yes : Solution().checkIfPrerequisite(n, edges, queries)) {
        cout << (yes ? "YES" : "NO") << '\n';
    }
}
