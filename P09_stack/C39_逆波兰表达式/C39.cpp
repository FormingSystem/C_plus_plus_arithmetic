#include <iostream>
#include <stack>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    if (!(std::cin >> n)) return 0;
    std::stack<long long> values;
    for (int i = 0; i < n; ++i) {
        std::string token;
        std::cin >> token;
        if (token != "+" && token != "-" && token != "*" && token != "/") {
            values.push(std::stoll(token));
            continue;
        }

        // 题面保证表达式合法，每次运算前至少有两个结果。
        long long right = values.top();
        values.pop();
        long long left = values.top();
        values.pop();
        if (token == "+") values.push(left + right);
        else if (token == "-") values.push(left - right);
        else if (token == "*") values.push(left * right);
        else values.push(left / right);
    }
    std::cout << values.top() << '\n';
}
