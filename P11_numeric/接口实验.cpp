// C++20 | gcd、accumulate 与 iota · 用法与题型，配套观察实验
#include <cassert>
#include <iostream>
#include <limits>
#include <numeric>
#include <vector>

using namespace std;

int main() {
    vector<double> parts{0.75, 0.75, 0.75};
    assert(accumulate(parts.begin(), parts.end(), 0) == 0);
    assert(accumulate(parts.begin(), parts.end(), 0.0) == 2.25);
    cout << "int=" << accumulate(parts.begin(), parts.end(), 0)
         << " double=" << accumulate(parts.begin(), parts.end(), 0.0) << '\n';
    vector<long long> ids(3);
    iota(ids.begin(), ids.end(), 2147483646LL);
    cout << ids.back() << ' ' << accumulate(ids.begin(), ids.end(), 0LL) << '\n';
    long long low = numeric_limits<int>::min();  // 本机 int 32 位，先扩宽。
    cout << gcd(low, 0LL) << ' ' << gcd(0,0) << '\n';
    assert(gcd(-18,12) == 6);
}
