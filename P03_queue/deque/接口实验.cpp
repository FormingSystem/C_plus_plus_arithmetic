// C++20 | deque · 用法与题型，配套观察实验
#include <array>
#include <cassert>
#include <cstdint>
#include <deque>
#include <iostream>

using namespace std;

template<class T>
void observe() {
    deque<T> q;
    for (int i = 0; i < 300; ++i) q.emplace_back();
    cout << "bytes=" << sizeof(T) << " jumps";
    int jumps = 0;
    for (size_t i = 1; i < q.size(); ++i) {
        auto prev = reinterpret_cast<uintptr_t>(&q[i - 1]);
        auto cur = reinterpret_cast<uintptr_t>(&q[i]);
        if (cur != prev + sizeof(T) && ++jumps <= 4) cout << ' ' << i;
    }
    cout << " count=" << jumps << '\n';
}

int main() {
    observe<int>();
    observe<array<int, 64>>();
    deque<int> q{7, 8};
    const int& seven = q.front();
    q.push_front(6);
    q.push_back(9);
    cout << "old-first=" << seven << " new-first=" << q.front() << '\n';
    assert(&seven == &q[1]);
    // 不再使用修改前的迭代器。在中间插入后，连 seven 也不能再用。
    q.insert(q.begin() + 1, 42);
    assert(q[1] == 42);
}
