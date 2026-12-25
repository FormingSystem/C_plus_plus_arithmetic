// C++20 | next_permutation · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <string>

using namespace std;

int main() {
    for (string s : {"aab", "aba", "baa", "aaa", "abc"}) {
        cout << s << " ->";
        int count = 0;
        do { cout << ' ' << s; ++count; }
        while (ranges::next_permutation(s).found);
        cout << " count=" << count << " reset=" << s << '\n';
        assert(ranges::is_sorted(s));
    }
}
