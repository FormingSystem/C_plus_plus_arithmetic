#include <algorithm>
#include <deque>
#include <iostream>
#include <limits>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, L, R;
    if (!(std::cin >> n >> L >> R)) return 0;
    std::vector<long long> prefix(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long x;
        std::cin >> x;
        prefix[i] = prefix[i - 1] + x;
    }

    long long best = std::numeric_limits<long long>::lowest();
    std::deque<int> q;
    for (int r = L; r <= n; ++r) {
        while (!q.empty() && q.front() < r - R) q.pop_front();
        int j = r - L;
        while (!q.empty() && prefix[q.back()] >= prefix[j]) q.pop_back();
        q.push_back(j);
        best = std::max(best, prefix[r] - prefix[q.front()]);
    }
    std::cout << best << '\n';
}
