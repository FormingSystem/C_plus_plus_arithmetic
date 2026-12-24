#include <algorithm>
#include <iostream>
#include <vector>

// 统计原区间 [l, r) 内的逆序对，返回时这段已经有序。
long long count_inversions(std::vector<int>& a, std::vector<int>& tmp, int l, int r) {
    if (r - l <= 1) return 0;
    int mid = l + (r - l) / 2;
    long long total = count_inversions(a, tmp, l, mid);
    total += count_inversions(a, tmp, mid, r);

    int i = l, j = mid, out = l;
    while (i < mid && j < r) {
        if (a[i] <= a[j]) {
            tmp[out++] = a[i++];
        } else {
            // 右边当前元素严格小于左边剩余的每个元素。
            total += mid - i;
            tmp[out++] = a[j++];
        }
    }
    while (i < mid) tmp[out++] = a[i++];
    while (j < r) tmp[out++] = a[j++];
    std::copy(tmp.begin() + l, tmp.begin() + r, a.begin() + l);
    return total;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::vector<int> a(n), tmp(n);
    for (int& x : a) std::cin >> x;
    std::cout << count_inversions(a, tmp, 0, n) << '\n';
}
