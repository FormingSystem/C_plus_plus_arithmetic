#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> a(n);
    for (int& x : a) std::cin >> x;
    std::sort(a.begin(), a.end());

    long long count = 0;
    for (int i = 0; i + 2 < n; ++i) {
        if (i > 0 && a[i] == a[i - 1]) continue;
        if (a[i] > 0) break;
        int left = i + 1, right = n - 1;
        while (left < right) {
            long long sum = 0LL + a[i] + a[left] + a[right];
            if (sum < 0) {
                ++left;
            } else if (sum > 0) {
                --right;
            } else {
                ++count;
                // 只跳过这一组已经计过的值，保留原数组的重复元素。
                int lo = a[left], hi = a[right];
                while (left < right && a[left] == lo) ++left;
                while (left < right && a[right] == hi) --right;
            }
        }
    }
    std::cout << count << '\n';
}
