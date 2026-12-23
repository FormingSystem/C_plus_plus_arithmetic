#include <array>
#include <iostream>
#include <string>

int main() {
    std::string s, t;
    std::cin >> s >> t;
    std::array<int, 26> delta{};
    for (char ch : s) ++delta[ch - 'a'];
    for (char ch : t) --delta[ch - 'a'];
    for (int value : delta) {
        if (value != 0) {
            std::cout << "NO\n";
            return 0;
        }
    }
    std::cout << "YES\n";
}
