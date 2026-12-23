#include <iostream>
#include <iterator>
#include <set>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    std::cin >> q;
    std::multiset<long long> values;
    while (q--) {
        char op;
        long long x;
        std::cin >> op >> x;
        if (op == '+') {
            values.insert(x);
        } else if (op == '-') {
            auto it = values.find(x);
            values.erase(it);
        } else if (values.empty()) {
            std::cout << "EMPTY\n";
        } else {
            auto right = values.lower_bound(x);
            if (right == values.begin()) {
                std::cout << *right << '\n';
            } else if (right == values.end()) {
                std::cout << *std::prev(right) << '\n';
            } else {
                long long a = *std::prev(right), b = *right;
                std::cout << (x - a <= b - x ? a : b) << '\n';
            }
        }
    }
}
