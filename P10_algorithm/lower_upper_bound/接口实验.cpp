// C++20 | lower_bound 与 upper_bound · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <iterator>
#include <set>

using namespace std;

// 用只允许前进的迭代器包装 set 的迭代器。计数包括求距离时的推进。
struct Cursor {
    using value_type = int;
    using difference_type = ptrdiff_t;
    using pointer = const int*;
    using reference = const int&;
    using iterator_category = forward_iterator_tag;
    set<int>::const_iterator it;
    int* increments = nullptr;
    reference operator*() const { return *it; }
    Cursor& operator++() { ++it; ++*increments; return *this; }
    Cursor operator++(int) { auto copy = *this; ++*this; return copy; }
    bool operator==(const Cursor& b) const { return it == b.it; }
};

int main() {
    for (int n : {2, 16, 1024}) {
        set<int> values;
        for (int i=0; i<n; ++i) values.insert(2*i);
        int steps=0, tests=0;
        Cursor b{values.begin(), &steps}, e{values.end(), &steps};
        auto found = lower_bound(b, e, n+1, [&](int x, int y) { ++tests; return x < y; });
        auto direct = values.lower_bound(n+1);
        assert(found.it == direct);
        cout << "n=" << n << " comparisons=" << tests << " increments=" << steps;
        if (direct == values.end()) cout << " end\n";
        else cout << " value=" << *direct << '\n';
    }
}
