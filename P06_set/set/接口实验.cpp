// C++20 | set · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <set>
#include <string>

using namespace std;

struct LengthOnly {
    bool operator()(const string& a, const string& b) const {
        return a.size() < b.size();
    }
};

int main() {
    set<string, LengthOnly> by_length;
    for (const char* p : {"ab", "xy", "abc"}) {
        auto [it, ok] = by_length.insert(p);
        cout << p << ' ' << ok << ' ' << *it << '\n';
    }
    assert(by_length.size() == 2);
    for (const char* query : {"zz", "z"}) {
        auto it = by_length.find(query);
        cout << query << " -> " << (it == by_length.end() ? "missing" : *it) << '\n';
    }
    set<string> normal{"ab","xy","abc"};
    assert(normal.size() == 3);
}
