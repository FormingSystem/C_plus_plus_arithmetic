// C++20 | vector 与动态规划 · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    vector<int> once(5), unlimited(5);
    for (int c = 4; c >= 2; --c) once[c] = max(once[c], once[c-2] + 4);
    for (int c = 2; c <= 4; ++c) unlimited[c] = max(unlimited[c], unlimited[c-2] + 4);
    cout << "once=" << once[4] << " unlimited=" << unlimited[4] << '\n';
    assert(once[4] == 4 && unlimited[4] == 8);
    for (size_t n : {10, 20}) {
        size_t cells = (size_t{1} << n) * n;
        cout << "n=" << n << " cells=" << cells << " bytes=" << cells * sizeof(int) << '\n';
    }
}
