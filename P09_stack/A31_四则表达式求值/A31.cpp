#include <iostream>
#include <stack>
#include <string>

long long evaluate(const std::string& s) {
    std::stack<long long> values;
    std::stack<char> ops;
    auto priority = [](char c) {
        if (c == '~') return 3;  // 负号只取一个操作数。
        return (c == '*' || c == '/') ? 2 : 1;
    };
    auto apply = [&] {
        char op = ops.top();
        ops.pop();
        long long right = values.top();
        values.pop();
        if (op == '~') {
            values.push(-right);
            return;
        }
        long long left = values.top();
        values.pop();
        if (op == '+') values.push(left + right);
        else if (op == '-') values.push(left - right);
        else if (op == '*') values.push(left * right);
        else values.push(left / right);
    };

    bool expectValue = true;
    for (std::size_t i = 0; i < s.size();) {
        char c = s[i];
        if (c >= '0' && c <= '9') {
            long long x = 0;
            while (i < s.size() && s[i] >= '0' && s[i] <= '9') {
                x = x * 10 + (s[i++] - '0');
            }
            values.push(x);
            expectValue = false;
            continue;
        }
        ++i;
        if (c == ' ') continue;
        if (c == '(') {
            ops.push(c);
            expectValue = true;
        } else if (c == ')') {
            while (ops.top() != '(') apply();
            ops.pop();
            expectValue = false;
        } else if (expectValue) {
            if (c == '-') ops.push('~');
        } else {
            while (!ops.empty() && ops.top() != '(' && priority(ops.top()) >= priority(c)) {
                apply();
            }
            ops.push(c);
            expectValue = true;
        }
    }
    while (!ops.empty()) apply();
    return values.top();
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::string s;
    std::getline(std::cin, s);
    if (!s.empty() && s.back() == '\r') s.pop_back();
    std::cout << evaluate(s) << '\n';
}
