#include <iostream>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream row(line);
        long long x, sum = 0;
        while (row >> x) sum += x;
        std::cout << sum << '\n';
    }
}
