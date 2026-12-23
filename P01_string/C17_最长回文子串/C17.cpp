#include <iostream>
#include <string>

int main() {
    std::string s;
    std::cin >> s;
    int n = static_cast<int>(s.size());
    int bestStart = 0, bestLen = 0;

    auto expand = [&](int l, int r) {
        while (l >= 0 && r < n && s[l] == s[r]) {
            --l;
            ++r;
        }
        int start = l + 1;
        int len = r - l - 1;
        if (len > bestLen || (len == bestLen && start < bestStart)) {
            bestStart = start;
            bestLen = len;
        }
    };

    for (int i = 0; i < n; ++i) {
        expand(i, i);
        expand(i, i + 1);
    }
    std::cout << s.substr(bestStart, bestLen) << '\n';
}
