#include <functional>
#include <iostream>
#include <queue>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::priority_queue<long long, std::vector<long long>, std::greater<long long>> heap;
    for (int i = 0; i < n; ++i) {
        long long weight;
        std::cin >> weight;
        heap.push(weight);
    }
    long long total = 0;
    while (heap.size() > 1) {
        long long a = heap.top();
        heap.pop();
        long long b = heap.top();
        heap.pop();
        total += a + b;
        heap.push(a + b);
    }
    std::cout << total << '\n';
}
