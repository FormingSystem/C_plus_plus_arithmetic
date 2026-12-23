#include <algorithm>
#include <array>
#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    std::array<int, 26> last;
    last.fill(-1);
    int left = 0, best = 0;
    for (int r = 0; r < static_cast<int>(s.size()); ++r) {
        int x = s[r] - 'a';
        left = std::max(left, last[x] + 1);
        last[x] = r;
        best = std::max(best, r - left + 1);
    }
    std::cout << best << '\n';
}
