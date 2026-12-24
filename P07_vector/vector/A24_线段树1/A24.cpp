#include <iostream>
#include <vector>

class SegmentTree {
    std::vector<long long> sum, lazy;

    void pull(int p) {
        sum[p] = sum[2 * p] + sum[2 * p + 1];
    }

    void apply(int p, int length, long long delta) {
        sum[p] += delta * length;  // 本段每项都增加 delta。
        lazy[p] += delta;  // 若有子段，它们还没有计入该增量。
    }

    void push(int p, int l, int r) {
        if (lazy[p] == 0) return;
        int mid = l + (r - l) / 2;
        apply(2 * p, mid - l + 1, lazy[p]);
        apply(2 * p + 1, r - mid, lazy[p]);
        lazy[p] = 0;
    }

public:
    explicit SegmentTree(int n) : sum(4 * n), lazy(4 * n) {}

    void build(int p, int l, int r, const std::vector<long long>& a) {
        if (l == r) {
            sum[p] = a[l];
            return;
        }
        int mid = l + (r - l) / 2;
        build(2 * p, l, mid, a);
        build(2 * p + 1, mid + 1, r, a);
        pull(p);
    }

    void add(int p, int l, int r, int ql, int qr, long long delta) {
        if (ql <= l && r <= qr) {
            apply(p, r - l + 1, delta);
            return;
        }
        push(p, l, r);
        int mid = l + (r - l) / 2;
        if (ql <= mid) add(2 * p, l, mid, ql, qr, delta);
        if (qr > mid) add(2 * p + 1, mid + 1, r, ql, qr, delta);
        pull(p);
    }

    long long query(int p, int l, int r, int ql, int qr) {
        if (ql <= l && r <= qr) return sum[p];
        push(p, l, r);
        int mid = l + (r - l) / 2;
        long long result = 0;
        if (ql <= mid) result += query(2 * p, l, mid, ql, qr);
        if (qr > mid) result += query(2 * p + 1, mid + 1, r, ql, qr);
        return result;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, q;
    if (!(std::cin >> n >> q)) return 0;
    std::vector<long long> a(n + 1);
    for (int i = 1; i <= n; ++i) std::cin >> a[i];
    SegmentTree tree(n);
    tree.build(1, 1, n, a);
    while (q--) {
        int op, l, r;
        std::cin >> op >> l >> r;
        if (op == 1) {
            long long delta;
            std::cin >> delta;
            tree.add(1, 1, n, l, r, delta);
        } else {
            std::cout << tree.query(1, 1, n, l, r) << '\n';
        }
    }
}
