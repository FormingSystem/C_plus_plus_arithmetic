#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::string line, result;
    std::getline(std::cin, line);
    bool need_space = false;
    for (unsigned char ch : line) {
        if (std::isalnum(ch)) {
            if (need_space) result += ' ';
            result += static_cast<char>(std::tolower(ch));
            need_space = false;
        } else {
            // 看见下一个词才补空格，开头和结尾都不会多出空格。
            need_space = !result.empty();
        }
    }
    if (result.empty()) std::cout << "EMPTY\n";
    else std::cout << result << '\n';
}
