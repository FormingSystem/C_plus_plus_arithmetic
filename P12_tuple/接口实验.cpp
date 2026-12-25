// C++20 | tuple · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <string>
#include <tuple>

using namespace std;

int main() {
    string name(80,'a');
    int rank = 3;
    auto saved = make_tuple(rank, name);
    auto refs = tie(rank, name);
    rank = 1;
    name.resize(3);
    cout << get<0>(saved) << ' ' << get<1>(saved).size() << '\n';
    cout << get<0>(refs) << ' ' << get<1>(refs).size() << '\n';
    assert(get<0>(refs) == 1 && get<1>(saved).size() == 80);
    auto a = make_tuple(9,8,1);
    auto b = make_tuple(9,8,2);
    assert(a < b);
}
