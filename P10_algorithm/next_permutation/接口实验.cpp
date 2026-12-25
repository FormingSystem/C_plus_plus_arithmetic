// C++20 | next_permutation · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <limits>
#include <string>

using namespace std;

int main() {
    static_assert(numeric_limits<int>::max() >= 479001600); // 12!
    for (string s : {"aab", "aba", "baa", "aaa", "abc", "abcdefghijklm"}) {
        if (s.size() > 12) {
            cout << s << " skipped (count may overflow)\n";
            continue;
        }
        cout << s << " ->";
        int count = 0;
        do { cout << ' ' << s; ++count; }
        while (ranges::next_permutation(s).found);
        cout << " count=" << count << " reset=" << s << '\n';
        assert(ranges::is_sorted(s));
    }
}
