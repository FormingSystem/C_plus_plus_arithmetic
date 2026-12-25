// C++20 | array · 用法与题型，配套观察实验
#include <array>
#include <cassert>
#include <iostream>
#include <stdexcept>

using namespace std;

int main() {
    array<int, 4> counters{7};
    cout << counters[0] << ' ' << counters.back() << '\n';
    array<int, 0> none{};
    assert(none.empty() && none.begin() == none.end());
    try { (void)counters.at(counters.size()); }
    catch (const out_of_range&) { cout << "range error\n"; }
    array<int, 26> letters{};
    array<int, 256> bytes{};
    cout << "26=" << sizeof(letters) << " 256=" << sizeof(bytes) << '\n';
}
