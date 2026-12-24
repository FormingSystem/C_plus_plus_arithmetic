#include <algorithm>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

// 从个位开始进位或借位。若指定方向的和为负，返回空串。
std::string digits(const std::vector<int>& columns, int sign) {
    std::string result;
    int carry = 0;
    for (int column : columns) {
        int total = sign * column + carry;
        int digit = (total % 10 + 10) % 10;
        result.push_back(static_cast<char>('0' + digit));
        carry = (total - digit) / 10;
    }
    if (carry < 0) return {};
    while (carry > 0) {
        result.push_back(static_cast<char>('0' + carry % 10));
        carry /= 10;
    }
    while (result.size() > 1 && result.back() == '0') result.pop_back();
    std::reverse(result.begin(), result.end());
    return result;
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream row(line);
        std::vector<int> columns(1);
        std::string x;
        while (row >> x) {
            int sign = x[0] == '-' ? -1 : 1;
            std::size_t start = (x[0] == '+' || x[0] == '-') ? 1 : 0;
            if (columns.size() < x.size() - start) columns.resize(x.size() - start);
            for (std::size_t i = x.size(); i > start; --i) {
                columns[x.size() - i] += sign * (x[i - 1] - '0');
            }
        }
        std::string sum = digits(columns, 1);
        if (sum.empty()) std::cout << '-' << digits(columns, -1);
        else std::cout << sum;
        std::cout << '\n';
    }
}
