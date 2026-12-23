#include <algorithm>
#include <iostream>
#include <limits>
#include <vector>

class SegmentTree {
    std::vector<long long> mx, lazy;

    void pull(int p) {
        mx[p] = std::max(mx[2 * p], mx[2 * p + 1]);
    }

    void apply(int p, long long delta) {
        mx[p] += delta;    // 本段最大值立即生效。
        lazy[p] += delta;  // 若有子段，它们还没有计入该增量。
    }

    void push(int p) {
        if (lazy[p] == 0) return;
        apply(2 * p, lazy[p]);
        apply(2 * p + 1, lazy[p]);
        lazy[p] = 0;
    }

public:
    explicit SegmentTree(int n) : mx(4 * n), lazy(4 * n) {}

    void build(int p, int l, int r, const std::vector<int>& a) {
        if (l == r) {
            mx[p] = a[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * p, l, mid, a);
        build(2 * p + 1, mid + 1, r, a);
        pull(p);
    }

    void add(int p, int l, int r, int ql, int qr, long long delta) {
        if (ql <= l && r <= qr) {
            apply(p, delta);
            return;
        }
        push(p);
        int mid = l + (r - l) / 2;
        if (ql <= mid) add(2 * p, l, mid, ql, qr, delta);
        if (qr > mid) add(2 * p + 1, mid + 1, r, ql, qr, delta);
        pull(p);
    }

    long long query(int p, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return mx[p];
        push(p);
        int mid = l + (r - l) / 2;
        long long best = std::numeric_limits<long long>::lowest();
        if (ql <= mid) best = std::max(best, query(2 * p, l, mid, ql, qr));
        if (qr > mid) best = std::max(best, query(2 * p + 1, mid + 1, r, ql, qr));
        return best;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<int> a(n + 1);
    for (int i = 1; i <= n; ++i) std::cin >> a[i];
    SegmentTree tree(n);
    tree.build(1, 1, n, a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 1) {
            int delta;
            std::cin >> delta;
            tree.add(1, 1, n, l, r, delta);
        } else {
            std::cout << tree.query(1, 1, n, l, r) << '\n';
        }
    }
}
