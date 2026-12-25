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
    // 本机使用 ASCII 兼容编码，a..z 连续。
    for (char c : {'z', '{'}) {
        if (c < 'a' || c > 'z') {
            cout << c << " skipped\n";
            continue;
        }
        ++letters.at(c - 'a');
        cout << c << " index=" << (c - 'a') << '\n';
    }
    array<int, 256> bytes{};
    cout << "26=" << sizeof(letters) << " 256=" << sizeof(bytes) << '\n';
}
