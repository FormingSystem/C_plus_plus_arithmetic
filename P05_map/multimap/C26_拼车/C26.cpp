#include <iostream>
#include <map>
#include <vector>
using namespace std;

class Solution {
public:
    bool carPooling(vector<vector<int>>& trips, int capacity) {
        multimap<int, int> events;
        for (const auto& t : trips) {
            events.emplace(t[1], t[0]);
            events.emplace(t[2], -t[0]);
        }
        int load = 0;
        for (auto it = events.begin(); it != events.end();) {
            auto stop = events.upper_bound(it->first);
            // 同站变化全部累加后检查容量，效果等同于先下后上。
            while (it != stop) {
                load += it->second;
                ++it;
            }
            if (load > capacity) return false;
        }
        return true;
    }
};

// 本地标准输入输出。平台提交保留上面的类型和方法，省略 main。
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, capacity;
    cin >> n >> capacity;
    vector<vector<int>> trips(n, vector<int>(3));
    for (auto& t : trips) cin >> t[0] >> t[1] >> t[2];
    cout << (Solution{}.carPooling(trips, capacity) ? "YES" : "NO") << '\n';
}
