#include <iostream>
#include <stack>
#include <string>
using namespace std;

int main() {
    string line;
    getline(cin, line);  // 空行也是一组有效输入。
    if (!line.empty() && line.back() == '\r') line.pop_back();
    stack<char> pending;
    for (char c : line) {
        if (c == '(' || c == '[' || c == '{') {
            pending.push(c);
            continue;
        }

        // 题面保证这里的 c 是右括号。
        char want = (c == ')') ? '(' : (c == ']' ? '[' : '{');
        if (pending.empty() || pending.top() != want) {
            cout << "NO\n";
            return 0;
        }
        pending.pop();
    }
    cout << (pending.empty() ? "YES" : "NO") << '\n';
}
