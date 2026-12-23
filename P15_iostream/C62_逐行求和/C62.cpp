#include <iostream>
#include <limits>
#include <sstream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    std::cin >> n;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::string line;
    for (int i = 0; i < n; ++i) {
        std::getline(std::cin, line);
        std::istringstream row(line);
        long long x, sum = 0;
        while (row >> x) sum += x;
        std::cout << sum << '\n';
    }
}
