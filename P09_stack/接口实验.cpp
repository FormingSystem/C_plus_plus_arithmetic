// C++20 | stack · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

int main() {
    struct Case { string input; size_t expected_peak; bool expected_valid; };
    const Case cases[] = {{"()()()", 1, true}, {"((()))", 3, true},
                          {"())(()", 1, false}, {"(()", 2, false}};
    for (const auto& [s, expected_peak, expected_valid] : cases) {
        stack<char, vector<char>> opens;
        size_t peak = 0;
        bool valid = true;
        for (char c : s) {
            if (c == '(') opens.push(c);
            else if (opens.empty()) { valid = false; break; }
            else opens.pop();
            peak = max(peak, opens.size());
        }
        cout << s << " peak=" << peak << " ok=" << (valid && opens.empty()) << '\n';
        assert(peak == expected_peak && (valid && opens.empty()) == expected_valid);
    }
}
