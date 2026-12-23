#include <array>
#include <iostream>
#include <string>

int main() {
    std::string s, p;
    std::cin >> s >> p;
    std::array<int, 26> need{}, window{};
    for (char ch : p) ++need[ch - 'a'];

    int n = static_cast<int>(s.size());
    int m = static_cast<int>(p.size());
    bool found = false;
    for (int r = 0; r < n; ++r) {
        ++window[s[r] - 'a'];
        if (r >= m) --window[s[r - m] - 'a'];
        if (r + 1 >= m && window == need) {
            if (found) std::cout << ' ';
            std::cout << r + 1 - m;
            found = true;
        }
    }
    if (!found) std::cout << -1;
    std::cout << '\n';
}
