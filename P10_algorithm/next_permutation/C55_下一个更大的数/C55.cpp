#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    std::cin >> s;
    if (std::next_permutation(s.begin(), s.end())) std::cout << s << '\n';
    else std::cout << "-1\n";
}
