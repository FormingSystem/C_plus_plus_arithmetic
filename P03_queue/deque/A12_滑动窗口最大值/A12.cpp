#include <deque>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, k;
    if (!(std::cin >> n >> k)) return 0;
    std::vector<int> a(n);
    std::deque<int> q;
    for (int i = 0; i < n; ++i) {
        std::cin >> a[i];
        int left = i - k + 1;
        while (!q.empty() && q.front() < left) q.pop_front();
        // 相等时保留新位置，它离开窗口更晚。
        while (!q.empty() && a[q.back()] <= a[i]) q.pop_back();
        q.push_back(i);
        if (left >= 0) {
            if (left > 0) std::cout << ' ';
            std::cout << a[q.front()];
        }
    }
    std::cout << '\n';
}
