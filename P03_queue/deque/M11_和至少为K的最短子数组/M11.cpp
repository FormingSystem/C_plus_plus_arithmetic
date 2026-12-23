#include <algorithm>
#include <deque>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long k;
    cin >> n >> k;
    vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long x;
        cin >> x;
        prefix[i] = prefix[i - 1] + x;
    }

    int best = n + 1;
    deque<int> candidates;
    for (int r = 0; r <= n; ++r) {
        // 已达标的左端以后只能生成更长的区间。
        while (!candidates.empty() && prefix[r] - prefix[candidates.front()] >= k) {
            best = min(best, r - candidates.front());
            candidates.pop_front();
        }
        // 新下标更晚且前缀和不大于旧下标，旧下标就失去优势。
        while (!candidates.empty() && prefix[candidates.back()] >= prefix[r]) {
            candidates.pop_back();
        }
        candidates.push_back(r);
    }

    cout << (best == n + 1 ? -1 : best) << '\n';
}
