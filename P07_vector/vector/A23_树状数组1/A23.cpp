#include <iostream>
#include <vector>

class Fenwick {
    int n;
    std::vector<long long> bit;

public:
    explicit Fenwick(int length) : n(length), bit(length + 1, 0) {}

    void add(int i, long long delta) {
        for (; i <= n; i += i & -i) bit[i] += delta;
    }

    long long prefix(int i) const {
        long long sum = 0;
        for (; i > 0; i -= i & -i) sum += bit[i];
        return sum;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    Fenwick tree(n);
    for (int i = 1; i <= n; ++i) {
        int value;
        std::cin >> value;
        tree.add(i, value);
    }
    while (q--) {
        int op, a, b;
        std::cin >> op >> a >> b;
        if (op == 1) tree.add(a, b);
        else std::cout << tree.prefix(b) - tree.prefix(a - 1) << '\n';
    }
}
