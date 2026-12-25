// C++20 | pair · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    vector<pair<int, int>> v{{8, 5}, {3, 1}, {8, 1}};
    sort(v.begin(), v.end());
    for (auto [finish, start] : v) cout << finish << ',' << start << ' ';
    cout << '\n';
    auto [x, y] = v[0];
    auto& [u, z] = v[0];
    y += 10;
    z += 1;
    cout << "copy=" << y << " original=" << v[0].second << '\n';
    assert(v[0].second == 2 && y == 11);
    pair<int, string> p{1, "x"};
    cout << "object=" << sizeof(p) << " length=" << p.second.size() << '\n';
    p.second.assign(80, 'x');
    cout << "object=" << sizeof(p) << " length=" << p.second.size() << '\n';
    assert(p.first == 1 && p.second.size() == 80);
}
