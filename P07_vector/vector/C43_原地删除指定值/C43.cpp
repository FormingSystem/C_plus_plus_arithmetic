#include <algorithm>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, x;
    if (!(std::cin >> n >> x)) return 0;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;

    // remove 保持其余元素的相对次序，erase 真正缩短数组。
    auto stop = std::remove(a.begin(), a.end(), x);
    a.erase(stop, a.end());

    std::cout << a.size();
    for (int value : a) std::cout << ' ' << value;
    std::cout << '\n';
}
