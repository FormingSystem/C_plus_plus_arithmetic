// C++20 | multimap · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <iterator>
#include <map>

using namespace std;

int main() {
    for (int k : {0, 1, 1000}) {
        multimap<int, int> records;
        for (int i = 0; i < k; ++i) records.emplace(7, i);
        records.emplace(8, -1);
        auto [b,e] = records.equal_range(7);
        if (b == e) {
            cout << "count=0\n";
            assert(k == 0 && b == records.begin());
            continue;
        }
        cout << "count=" << distance(b, e) << " first=" << b->second
             << " last=" << prev(e)->second << '\n';
        records.erase(b);
        auto erased = records.erase(7);
        cout << "erase-rest=" << erased << '\n';
        assert(erased == static_cast<size_t>(k - 1) && records.size() == 1);
    }
}
