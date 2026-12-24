#include <iostream>
#include <queue>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    long long k;
    if (!(std::cin >> n >> k)) return 0;
    std::queue<int> q;
    for (int id = 1; id <= n; ++id) q.push(id);

    for (int remaining = n; remaining > 0; --remaining) {
        // 队首已报 1，完整一圈不改变相对顺序。
        long long steps = (k - 1) % remaining;
        for (long long i = 0; i < steps; ++i) {
            int id = q.front();
            q.pop();
            q.push(id);
        }
        if (remaining != n) std::cout << ' ';
        std::cout << q.front();
        q.pop();
    }
    std::cout << '\n';
}
