// C++20 | list 与 unordered_map · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <iterator>
#include <list>
#include <unordered_map>

using namespace std;

int main() {
    list<int> order{1,2};
    unordered_map<int, list<int>::iterator> pos;
    pos.emplace(1, order.begin());
    pos.emplace(2, next(order.begin()));
    auto node = pos.at(2);
    int* address = &*node;
    auto before = pos.bucket_count();
    pos.rehash(before + 100);
    order.splice(order.begin(), order, node);
    cout << "buckets=" << before << " -> " << pos.bucket_count()
         << " front=" << order.front() << " same-node=" << (address == &order.front()) << '\n';
    assert(pos.at(2) == order.begin() && address == &*node);
    pos.erase(order.back());
    order.pop_back();
    assert(!pos.contains(1));
}
