// C++20 | min 与 max · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int first = 5, second = 5;
    const int& x = max(first, second);
    auto [lo, hi] = minmax(first, second);
    cout << "max-first=" << (&x == &first) << " minmax-last=" << (&hi == &second) << '\n';
    assert(&lo == &first && &hi == &second);
    vector<int> v{2, 5, 5};
    auto left = max_element(v.begin(), v.end());
    auto right = minmax_element(v.begin(), v.end()).second;
    cout << left - v.begin() << ' ' << right - v.begin() << '\n';
    assert(left == v.begin() + 1 && right == v.begin() + 2);
}
