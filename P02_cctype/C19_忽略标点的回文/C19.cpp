#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::string s;
    std::getline(std::cin, s);
    std::string clean;
    for (unsigned char ch : s) {
        if (std::isalnum(ch)) {
            clean.push_back(static_cast<char>(std::tolower(ch)));
        }
    }

    int left = 0, right = static_cast<int>(clean.size()) - 1;
    while (left < right) {
        if (clean[left] != clean[right]) {
            std::cout << "NO\n";
            return 0;
        }
        ++left;
        --right;
    }
    std::cout << "YES\n";
}
