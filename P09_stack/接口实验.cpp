// C++20 | stack · 用法与题型，配套观察实验
#include <algorithm>
#include <cassert>
#include <iostream>
#include <stack>
#include <string>
#include <vector>

using namespace std;

int main() {
    for (string s : {"()()()", "((()))", "())(()"}) {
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
    }
}
