#include <iostream>
#include <stack>
#include <string>
#include <vector>

class Solution {
public:
    int evalRPN(std::vector<std::string>& tokens) {
        std::stack<int> values;
        for (const auto& token : tokens) {
            if (token != "+" && token != "-" && token != "*" && token != "/") {
                values.push(std::stoi(token));
                continue;
            }
            int right = values.top();
            values.pop();
            int left = values.top();
            values.pop();
            if (token == "+") values.push(left + right);
            else if (token == "-") values.push(left - right);
            else if (token == "*") values.push(left * right);
            else values.push(left / right);
        }
        return values.top();
    }
};

// 本地标准输入输出。平台提交时保留上面的类和头文件。
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    std::cin >> n;
    std::vector<std::string> tokens(n);
    for (auto& token : tokens) std::cin >> token;
    std::cout << Solution{}.evalRPN(tokens) << '\n';
}
