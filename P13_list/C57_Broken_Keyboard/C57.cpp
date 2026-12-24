#include <iostream>
#include <list>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string keys;
    while (std::cin >> keys) {
        std::list<char> line;
        auto cursor = line.end();
        for (char c : keys) {
            if (c == '[') cursor = line.begin();
            else if (c == ']') cursor = line.end();
            else line.insert(cursor, c);
        }
        for (char c : line) std::cout << c;
        std::cout << '\n';
    }
}
