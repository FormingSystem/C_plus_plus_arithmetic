#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, x;
    if (!(std::cin >> n >> x)) return 0;
    std::vector<int> a(n);
    for (int& value : a) std::cin >> value;

    // std::erase 的返回值是删除数，题目要求输出剩余数。
    std::erase(a, x);

    std::cout << a.size();
    for (int value : a) std::cout << ' ' << value;
    std::cout << '\n';
}
