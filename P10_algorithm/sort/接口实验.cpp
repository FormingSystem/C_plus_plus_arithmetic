// C++20 | sort 与 copy · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

int main() {
    for (int n : {16,17,32,33,128}) {
        vector<int> a(n);
        iota(a.begin(),a.end(),0);
        for (int mode=0; mode<3; ++mode) {
            auto b = a;
            if (mode == 1) reverse(b.begin(), b.end());
            if (mode == 2) fill(b.begin(), b.end(), 0);
            int calls = 0;
            sort(b.begin(), b.end(), [&](int x, int y) { ++calls; return x < y; });
            assert(is_sorted(b.begin(), b.end()));
            cout << n << '/' << mode << '=' << calls << ' ';
        }
        cout << '\n';
    }
    vector<int> a{1,2,3,4};
    copy_backward(a.begin(), a.end()-1, a.end());
    assert((a == vector<int>{1,1,2,3}));
}
