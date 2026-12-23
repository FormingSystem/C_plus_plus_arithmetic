#include <iostream>
#include <stack>
#include <string>

int priority(char op) {
    return (op == '*' || op == '/') ? 2 : 1;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string expr;
    if (!std::getline(std::cin, expr)) return 0;
    if (!expr.empty() && expr.back() == '\r') expr.pop_back();  // 兼容未自动转换的 CRLF
    std::stack<long long> values;
    std::stack<char> ops;

    auto apply = [&]() {
        char op = ops.top();
        ops.pop();
        // 后读到的右操作数先出栈。
        long long right = values.top();
        values.pop();
        long long left = values.top();
        values.pop();
        if (op == '+') values.push(left + right);
        else if (op == '-') values.push(left - right);
        else if (op == '*') values.push(left * right);
        else values.push(left / right);
    };

    for (std::size_t i = 0; i < expr.size();) {
        char c = expr[i];
        if (c >= '0' && c <= '9') {
            long long value = 0;
            while (i < expr.size() && expr[i] >= '0' && expr[i] <= '9') {
                value = value * 10 + (expr[i] - '0');
                ++i;
            }
            values.push(value);
            continue;
        }
        ++i;
        if (c == ' ') continue;
        if (c == '(') {
            ops.push(c);
        } else if (c == ')') {
            while (ops.top() != '(') apply();
            ops.pop();
        } else {
            // 左结合运算符遇到同优先级也要先结算栈顶。
            while (!ops.empty() && ops.top() != '(' &&
                   priority(ops.top()) >= priority(c)) {
                apply();
            }
            ops.push(c);
        }
    }
    while (!ops.empty()) apply();
    std::cout << values.top() << '\n';
}
