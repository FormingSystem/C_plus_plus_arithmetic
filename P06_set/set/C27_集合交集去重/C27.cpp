#include <iostream>
#include <set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    std::cin >> n >> m;
    std::set<int> left, common;
    for (int i = 0; i < n; ++i) {
        int x;
        std::cin >> x;
        left.insert(x);
    }
    for (int i = 0; i < m; ++i) {
        int x;
        std::cin >> x;
        if (left.find(x) != left.end()) common.insert(x);
    }

    if (common.empty()) std::cout << "EMPTY";
    for (auto it = common.begin(); it != common.end(); ++it) {
        if (it != common.begin()) std::cout << ' ';
        std::cout << *it;
    }
    std::cout << '\n';
}
