// C++20 | vector · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

struct Item {
    int value;
    static inline int copies = 0, moves = 0;
    explicit Item(int x) : value(x) {}
    Item(const Item& x) : value(x.value) { ++copies; }
    Item(Item&& x) noexcept : value(x.value) { ++moves; }
};

int main() {
    vector<int> v;
    cout << "growth";
    for (int i = 0; i < 65; ++i) {
        auto cap = v.capacity();
        v.push_back(i);
        if (cap != v.capacity()) cout << ' ' << v.capacity();
    }
    cout << '\n';
    for (bool reserve_first : {false, true}) {
        vector<Item> a;
        if (reserve_first) a.reserve(64);
        Item::moves = Item::copies = 0;
        for (int i = 0; i < 64; ++i) a.emplace_back(i);
        cout << "reserved=" << reserve_first << " moves=" << Item::moves
             << " copies=" << Item::copies << '\n';
        auto capacity = a.capacity();
        a.clear();
        assert(a.empty() && a.capacity() == capacity);
    }
    vector<bool> bits(4);
    auto proxy = bits[0];
    bool snapshot = bits[0];
    bits[0] = true;
    cout << "proxy=" << proxy << " value=" << snapshot << '\n';
    assert(proxy && !snapshot);
}
