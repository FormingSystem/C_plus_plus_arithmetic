#include <cctype>
#include <iostream>
#include <string>

int main() {
    std::string name;
    std::getline(std::cin, name);
    if (name.empty()) {
        std::cout << "NO\n";
        return 0;
    }
    unsigned char first = static_cast<unsigned char>(name.front());
    bool valid = std::isalpha(first) || first == '_';
    for (std::size_t i = 1; valid && i < name.size(); ++i) {
        unsigned char ch = static_cast<unsigned char>(name[i]);
        valid = std::isalnum(ch) || ch == '_';
    }
    std::cout << (valid ? "YES" : "NO") << '\n';
}
