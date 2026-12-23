#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    if (std::ranges::next_permutation(s).found) std::cout << s << '\n';
    else std::cout << "-1\n";
}
