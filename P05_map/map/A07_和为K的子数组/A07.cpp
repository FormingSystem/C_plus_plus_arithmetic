#include <iostream>
#include <map>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    long long k;
    std::cin >> n >> k;
    std::map<long long, int> freq;
    freq[0] = 1;  // 位置 0 的空前缀
    long long sum = 0, answer = 0;
    for (int r = 1; r <= n; ++r) {
        long long x;
        std::cin >> x;
        sum += x;
        auto it = freq.find(sum - k);
        if (it != freq.end()) answer += it->second;
        ++freq[sum];  // 当前前缀只能作为以后某段的左边界
    }
    std::cout << answer << '\n';
}
