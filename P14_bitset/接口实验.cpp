// C++20 | bitset · 用法与题型，配套观察实验
#include <bitset>
#include <cassert>
#include <iostream>

using namespace std;

int main() {
    cout << "bytes=" << sizeof(bitset<63>) << ' ' << sizeof(bitset<64>) << ' '
         << sizeof(bitset<65>) << '\n';
    bitset<8> a;
    a.set(0).set(3);
    for (size_t d : {0,4,5,8}) {
        auto shifted = a << d;
        cout << "shift=" << d << ' ' << shifted << " count=" << shifted.count() << '\n';
    }
    assert((a << 8).none() && (a << 4).test(7));
}
