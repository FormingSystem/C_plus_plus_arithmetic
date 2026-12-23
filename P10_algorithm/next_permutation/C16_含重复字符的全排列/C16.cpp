#include <algorithm>
#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    std::string s;
    if (!(std::cin >> s)) return 0;
    // ASCII 中大写英文字母先于小写，默认比较符合题目的顺序。
    std::ranges::sort(s);
    do {
        std::cout << s << '\n';
    } while (std::ranges::next_permutation(s).found);
}
